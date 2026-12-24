#include "nowplaying.h"

#include "http.h"
#include "log.h"
#include "settings.h"
#include "text_util.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace ep {

double NowPlayingSnapshot::PositionNow() const {
    double pos = position;
    if (hasSong && !isPaused) {
        pos += std::chrono::duration<double>(std::chrono::steady_clock::now() - sampledAt).count();
    }
    if (duration > 0.0) pos = std::min(pos, duration);
    return std::max(pos, 0.0);
}

namespace {

// ---- a small JSON reader -------------------------------------------------------------------------------------------

struct Json {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    std::string text;  // String, or a number as written
    bool boolean = false;
    std::vector<std::string> keys;  // Object
    std::vector<Json> values;       // Object (parallel to keys) or Array
};

class JsonParser {
public:
    explicit JsonParser(const std::string& s) : s_(s) {}
    bool Parse(Json& out) {
        Skip();
        return Value(out, 0);
    }

private:
    const std::string& s_;
    size_t p_ = 0;

    void Skip() {
        while (p_ < s_.size() && (s_[p_] == ' ' || s_[p_] == '\t' || s_[p_] == '\r' || s_[p_] == '\n')) ++p_;
    }
    bool Literal(const char* word) {
        const size_t n = std::strlen(word);
        if (s_.compare(p_, n, word) != 0) return false;
        p_ += n;
        return true;
    }
    bool Str(std::string& out) {
        if (p_ >= s_.size() || s_[p_] != '"') return false;
        ++p_;
        out.clear();
        std::wstring pending;  // UTF-16 units of \uXXXX escapes
        auto flush = [&] {
            if (!pending.empty()) {
                out += ToUtf8(pending);
                pending.clear();
            }
        };
        while (p_ < s_.size()) {
            const char c = s_[p_];
            if (c == '"') {
                flush();
                ++p_;
                return true;
            }
            if (c == '\\' && p_ + 1 < s_.size()) {
                const char e = s_[p_ + 1];
                if (e == 'u') {
                    if (p_ + 6 > s_.size()) return false;
                    pending.push_back(static_cast<wchar_t>(strtoul(s_.substr(p_ + 2, 4).c_str(), nullptr, 16)));
                    p_ += 6;
                    continue;
                }
                flush();
                out.push_back(e == 'n' ? '\n' : e == 't' ? '\t' : e == 'r' ? '\r' : e == 'b' ? '\b' : e == 'f' ? '\f' : e);
                p_ += 2;
                continue;
            }
            flush();
            out.push_back(c);
            ++p_;
        }
        return false;
    }
    bool Value(Json& out, int depth) {
        if (depth > 24 || p_ >= s_.size()) return false;
        const char c = s_[p_];
        if (c == '{') {
            ++p_;
            out.type = Json::Object;
            Skip();
            if (p_ < s_.size() && s_[p_] == '}') {
                ++p_;
                return true;
            }
            for (;;) {
                Skip();
                std::string key;
                if (!Str(key)) return false;
                Skip();
                if (p_ >= s_.size() || s_[p_] != ':') return false;
                ++p_;
                Skip();
                Json v;
                if (!Value(v, depth + 1)) return false;
                out.keys.push_back(std::move(key));
                out.values.push_back(std::move(v));
                Skip();
                if (p_ >= s_.size()) return false;
                if (s_[p_] == ',') {
                    ++p_;
                    continue;
                }
                if (s_[p_] == '}') {
                    ++p_;
                    return true;
                }
                return false;
            }
        }
        if (c == '[') {
            ++p_;
            out.type = Json::Array;
            Skip();
            if (p_ < s_.size() && s_[p_] == ']') {
                ++p_;
                return true;
            }
            for (;;) {
                Skip();
                Json v;
                if (!Value(v, depth + 1)) return false;
                out.values.push_back(std::move(v));
                Skip();
                if (p_ >= s_.size()) return false;
                if (s_[p_] == ',') {
                    ++p_;
                    continue;
                }
                if (s_[p_] == ']') {
                    ++p_;
                    return true;
                }
                return false;
            }
        }
        if (c == '"') {
            out.type = Json::String;
            return Str(out.text);
        }
        if (Literal("true")) {
            out.type = Json::Bool;
            out.boolean = true;
            return true;
        }
        if (Literal("false")) {
            out.type = Json::Bool;
            out.boolean = false;
            return true;
        }
        if (Literal("null")) {
            out.type = Json::Null;
            return true;
        }
        const size_t start = p_;
        while (p_ < s_.size() && strchr("+-0123456789.eE", s_[p_])) ++p_;
        if (p_ == start) return false;
        out.type = Json::Number;
        out.text = s_.substr(start, p_ - start);
        return true;
    }
};

const Json* Child(const Json& obj, const char* key) {
    if (obj.type != Json::Object) return nullptr;
    for (size_t i = 0; i < obj.keys.size(); ++i) {
        if (obj.keys[i] == key) return &obj.values[i];
    }
    return nullptr;
}

std::string StrOf(const Json* v) {
    return v && (v->type == Json::String || v->type == Json::Number) ? v->text : std::string();
}

double NumOf(const Json* v, double fallback = 0.0) {
    if (!v || (v->type != Json::Number && v->type != Json::String) || v->text.empty()) return fallback;
    char* end = nullptr;
    const double value = std::strtod(v->text.c_str(), &end);
    return end != v->text.c_str() ? value : fallback;
}

bool BoolOf(const Json* v, bool fallback = false) {
    if (!v || v->type != Json::Bool) return fallback;
    return v->boolean;
}

bool ParseBody(const std::vector<uint8_t>& body, Json& root) {
    if (body.empty()) return false;
    std::string text(body.begin(), body.end());
    return JsonParser(text).Parse(root);
}

std::wstring ServiceUrl() {
    std::wstring url = GetSettings().nowPlayingUrl;
    while (!url.empty() && url.back() == L'/') url.pop_back();
    if (url.empty()) url = L"http://127.0.0.1:9863";
    return url;
}

struct Query {
    bool hasSong = false;
    bool paused = false;
    double positionSec = 0.0;
    double duration = 0.0;
    std::string id, title, artist, album, cover;
};

bool FetchQuery(const std::wstring& base, Query& q) {
    std::vector<uint8_t> body;
    if (!HttpGet(base + L"/api/query", body, 1500, 512 * 1024, true)) return false;
    Json root;
    if (!ParseBody(body, root)) return false;
    const Json* player = Child(root, "player");
    const Json* track = Child(root, "track");
    if (!player || player->type != Json::Object) return false;
    q.hasSong = BoolOf(Child(*player, "hasSong"), false);
    q.paused = BoolOf(Child(*player, "isPaused"), false);
    q.positionSec = NumOf(Child(*player, "seekbarCurrentPosition"), 0.0);
    if (track && track->type == Json::Object) {
        q.id = StrOf(Child(*track, "id"));
        q.title = StrOf(Child(*track, "title"));
        q.artist = StrOf(Child(*track, "author"));
        q.album = StrOf(Child(*track, "album"));
        q.cover = StrOf(Child(*track, "cover"));
        q.duration = NumOf(Child(*track, "duration"), 0.0);
    }
    return true;
}

bool FetchProgress(const std::wstring& base, double& seconds) {
    std::vector<uint8_t> body;
    if (!HttpGet(base + L"/api/query/progress", body, 900, 64 * 1024, true)) return false;
    Json root;
    if (!ParseBody(body, root)) return false;
    const Json* progress = Child(root, "progress");
    if (!progress || progress->type != Json::Number) return false;
    seconds = NumOf(progress, -1.0) / 1000.0;
    return seconds >= 0.0;
}

// ---- LRC -----------------------------------------------------------------------------------------------------------

bool DigitsOnly(const std::wstring& s) {
    if (s.empty()) return false;
    for (wchar_t c : s) {
        if (c < L'0' || c > L'9') return false;
    }
    return true;
}

bool ParseTimeTag(const std::wstring& tag, double& seconds) {
    const size_t colon = tag.find(L':');
    if (colon == std::wstring::npos || colon == 0) return false;
    const std::wstring mm = tag.substr(0, colon);
    if (!DigitsOnly(mm)) return false;
    const std::wstring rest = tag.substr(colon + 1);
    const size_t dot = rest.find_first_of(L".:");
    std::wstring ss = dot == std::wstring::npos ? rest : rest.substr(0, dot);
    if (!DigitsOnly(ss)) return false;
    double frac = 0.0;
    if (dot != std::wstring::npos) {
        const std::wstring f = rest.substr(dot + 1);
        if (!DigitsOnly(f)) return false;
        double div = 1.0;
        for (size_t i = 0; i < f.size(); ++i) div *= 10.0;
        frac = std::wcstod(f.c_str(), nullptr) / div;
    }
    seconds = std::wcstod(mm.c_str(), nullptr) * 60.0 + std::wcstod(ss.c_str(), nullptr) + frac;
    return true;
}

std::wstring TrimWide(std::wstring s) {
    size_t b = 0, e = s.size();
    while (b < e && iswspace(s[b])) ++b;
    while (e > b && iswspace(s[e - 1])) --e;
    return s.substr(b, e - b);
}

std::vector<LyricLine> ParseLrc(const std::string& utf8) {
    std::vector<LyricLine> out;
    if (utf8.empty()) return out;
    std::wstring text = ToWide(utf8);
    if (!text.empty() && text[0] == 0xFEFF) text.erase(0, 1);

    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        start = end == text.size() ? text.size() + 1 : end + 1;

        std::vector<double> times;
        size_t pos = 0;
        while (pos < line.size() && line[pos] == L'[') {
            const size_t close = line.find(L']', pos + 1);
            if (close == std::wstring::npos) break;
            double t = 0.0;
            if (ParseTimeTag(line.substr(pos + 1, close - pos - 1), t)) times.push_back(t);
            pos = close + 1;
        }
        std::wstring lyric = TrimWide(line.substr(pos));
        if (times.empty() || lyric.empty()) continue;
        for (double t : times) out.push_back(LyricLine{t, lyric});
    }
    std::stable_sort(out.begin(), out.end(), [](const LyricLine& a, const LyricLine& b) { return a.time < b.time; });
    return out;
}

std::shared_ptr<LyricData> FetchLyrics(const std::wstring& base) {
    std::vector<uint8_t> body;
    if (!HttpGet(base + L"/api/lyric", body, 2000, 2u * 1024 * 1024, true)) return nullptr;
    Json root;
    if (!ParseBody(body, root)) return nullptr;
    const std::string lrc = StrOf(Child(root, "lrc"));
    if (lrc.empty()) return nullptr;
    auto data = std::make_shared<LyricData>();
    data->lines = ParseLrc(lrc);
    if (data->lines.empty()) return nullptr;
    const std::string translated = StrOf(Child(root, "translatedLyric"));
    if (!translated.empty()) data->translation = ParseLrc(translated);
    return data;
}

std::mutex g_mx;
NowPlayingSnapshot g_snap;
std::thread g_thread;
std::atomic<bool> g_stop{false};

void ForgetSongLocked() {
    if (!g_snap.hasSong && !g_snap.cover && !g_snap.lyrics) return;
    g_snap.hasSong = false;
    g_snap.isPaused = false;
    g_snap.title.clear();
    g_snap.artist.clear();
    g_snap.album.clear();
    g_snap.duration = 0.0;
    g_snap.position = 0.0;
    g_snap.cover.reset();
    g_snap.lyrics.reset();
    ++g_snap.trackSerial;
    ++g_snap.coverSerial;
    g_snap.sampledAt = std::chrono::steady_clock::now();
}

void Run() {
    const int pollMs = std::max(250, std::min(5000, GetSettings().nowPlayingPollMs));
    std::string trackKey;
    std::string coverTryUrl;
    int coverFailures = 0;
    std::string lyricTryKey;
    int lyricFailures = 0;
    bool serviceDown = false;

    while (!g_stop) {
        const auto cycleStart = std::chrono::steady_clock::now();
        const std::wstring base = ServiceUrl();

        Query q;
        if (!FetchQuery(base, q)) {
            if (!serviceDown) Logf("NOWPLAYING service unavailable at %s", ToUtf8(base).c_str());
            serviceDown = true;
            {
                std::lock_guard<std::mutex> lock(g_mx);
                g_snap.active = false;
                ForgetSongLocked();
            }
            trackKey.clear();
            lyricTryKey.clear();
            coverTryUrl.clear();
            std::this_thread::sleep_for(std::chrono::milliseconds(pollMs));
            continue;
        }
        if (serviceDown) {
            serviceDown = false;
            Logf("NOWPLAYING service connected at %s", ToUtf8(base).c_str());
        }
        if (!q.hasSong) {
            {
                std::lock_guard<std::mutex> lock(g_mx);
                g_snap.active = true;
                ForgetSongLocked();
            }
            trackKey.clear();
            lyricTryKey.clear();
            coverTryUrl.clear();
            lyricFailures = 0;
            coverFailures = 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(pollMs));
            continue;
        }

        double position = q.positionSec;
        double progressSec = 0.0;
        if (FetchProgress(base, progressSec)) position = progressSec;
        if (position < 0.0) position = 0.0;
        if (q.duration > 0.0) position = std::min(position, q.duration);

        const std::string key = q.id + "|" + q.title + "|" + q.artist + "|" + q.album;
        NowPlayingSnapshot next;
        {
            std::lock_guard<std::mutex> lock(g_mx);
            next = g_snap;
        }
        if (key != trackKey) {
            trackKey = key;
            ++next.trackSerial;
            ++next.coverSerial;
            next.cover.reset();
            next.lyrics.reset();
            coverTryUrl.clear();
            coverFailures = 0;
            lyricTryKey.clear();
            lyricFailures = 0;
            Logf("NOWPLAYING track: '%s' - '%s' (%s) %.0fs", q.title.c_str(), q.artist.c_str(), q.album.c_str(),
                 q.duration);
        }
        next.active = true;
        next.hasSong = true;
        next.isPaused = q.paused;
        next.title = q.title;
        next.artist = q.artist;
        next.album = q.album;
        next.duration = q.duration;
        next.position = position;
        next.sampledAt = std::chrono::steady_clock::now();
        {
            std::lock_guard<std::mutex> lock(g_mx);
            g_snap = next;
        }

        if (GetSettings().nowPlayingLyrics && !next.lyrics && !next.title.empty()) {
            if (lyricTryKey != key) {
                lyricTryKey = key;
                lyricFailures = 0;
            }
            if (lyricFailures < 3) {
                auto lyrics = FetchLyrics(base);
                if (lyrics) {
                    bool applied = false;
                    {
                        std::lock_guard<std::mutex> lock(g_mx);
                        if (g_snap.trackSerial == next.trackSerial && !g_snap.lyrics) {
                            g_snap.lyrics = lyrics;
                            applied = true;
                        }
                    }
                    if (applied) {
                        Logf("NOWPLAYING lyrics: %zu lines, translation %zu lines", lyrics->lines.size(),
                             lyrics->translation.size());
                    }
                    lyricFailures = 100;  // done for this track
                } else {
                    ++lyricFailures;
                    if (lyricFailures == 1) Logf("NOWPLAYING lyric fetch failed for '%s'", q.title.c_str());
                }
            }
        }

        if (!next.cover && !q.cover.empty()) {
            if (coverTryUrl != q.cover) {
                coverTryUrl = q.cover;
                coverFailures = 0;
            }
            if (coverFailures < 3) {
                std::vector<uint8_t> bytes;
                if (HttpGet(ToWide(q.cover), bytes, 4000, 8u * 1024 * 1024) && !bytes.empty()) {
                    auto image = std::make_shared<std::vector<uint8_t>>(std::move(bytes));
                    bool applied = false;
                    {
                        std::lock_guard<std::mutex> lock(g_mx);
                        if (g_snap.trackSerial == next.trackSerial && !g_snap.cover) {
                            g_snap.cover = image;
                            ++g_snap.coverSerial;
                            applied = true;
                        }
                    }
                    if (applied) Logf("NOWPLAYING cover loaded: %zu bytes", image->size());
                    coverFailures = 100;
                } else {
                    ++coverFailures;
                    if (coverFailures == 1) Logf("NOWPLAYING cover fetch failed: %s", q.cover.c_str());
                }
            }
        }

        const std::chrono::milliseconds spent =
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - cycleStart);
        const auto rest = std::chrono::milliseconds(pollMs) - spent;
        if (rest.count() > 0) std::this_thread::sleep_for(rest);
    }
}

}  // namespace

void NowPlayingStart() {
    g_stop = false;
    g_thread = std::thread(Run);
}

void NowPlayingStop() {
    g_stop = true;
    if (g_thread.joinable()) g_thread.join();
}

NowPlayingSnapshot NowPlayingGetSnapshot() {
    std::lock_guard<std::mutex> lock(g_mx);
    return g_snap;
}

}  // namespace ep
