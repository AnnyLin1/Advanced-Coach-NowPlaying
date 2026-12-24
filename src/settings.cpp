#include "settings.h"

#include "log.h"
#include "text_util.h"

#include <algorithm>
#include <cstdio>

namespace ep {
namespace {

Settings g_settings;

void EnsureKey(const std::wstring& ini, const wchar_t* section, const wchar_t* key, const wchar_t* value) {
    wchar_t buf[8];
    GetPrivateProfileStringW(section, key, L"\x01", buf, 8, ini.c_str());
    if (buf[0] == L'\x01') WritePrivateProfileStringW(section, key, value, ini.c_str());
}

// Keys of older builds that are not user settings any more: removed unless somebody changed them.
void DropIfDefault(const std::wstring& ini, const wchar_t* section, const wchar_t* key, int defaultValue) {
    const int marker = -987654;
    int v = static_cast<int>(GetPrivateProfileIntW(section, key, marker, ini.c_str()));
    if (v == defaultValue) WritePrivateProfileStringW(section, key, nullptr, ini.c_str());
}

}  // namespace

const Settings& GetSettings() { return g_settings; }

void LoadSettings(const std::wstring& dir) {
    std::wstring ini = dir + L"\\CoachNowPlaying.ini";
    if (GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES) {
        FILE* f = _wfopen(ini.c_str(), L"wb");
        if (f) {
            const char text[] =
                "; CoachNowPlaying settings\r\n"
                "\r\n"
                "[screen]\r\n"
                "; 1 = flip the picture vertically. Set to 1 if the music picture is upside down.\r\n"
                "flip_vertical=0\r\n"
                "; 1 = fit the picture to the shape of each vehicle's display. 0 = off (plain mapping). 2 = only measure and log.\r\n"
                "auto_fit=0\r\n"
                "\r\n"
                "[media]\r\n"
                "; Only show media from apps whose name contains this text. Empty = any player.\r\n"
                "app_filter=spotify\r\n"
                "\r\n"
                "[radio]\r\n"
                "; 1 = look up song covers and station logos online (iTunes, Deezer, radio-browser.info). 0 = off.\r\n"
                "cover_lookup=1\r\n"
                "; 1 = use the optional file CoachNowPlaying.sources.ini (extra song sources for stations that only send a show name).\r\n"
                "; 0 = never use it.\r\n"
                "extra_sources=1\r\n"
                "\r\n"
                "[touch]\r\n"
                "; 1 = the buttons on the screen can be clicked with the mouse.\r\n"
                "enabled=1\r\n"
                "\r\n"
                "[nowplaying]\r\n"
                "; 1 = read the current song from the local Now Playing service first (radio and media players\r\n"
                "; are used when the service has no song). 0 = never use the service.\r\n"
                "enabled=1\r\n"
                "; Base address of the Now Playing service (its web page is http://127.0.0.1:9863).\r\n"
                "url=http://127.0.0.1:9863\r\n"
                "; How often the song and progress are polled, in milliseconds (250..5000).\r\n"
                "poll_ms=1000\r\n"
                "; 1 = load synced lyrics from the service (GET /api/lyric).\r\n"
                "lyrics=1\r\n"
                "; 1 = show the translated lyric line when the service provides one.\r\n"
                "translation=1\r\n"
                "; Lyrics are shown this many milliseconds later (the service's own page uses 130).\r\n"
                "offset_ms=130\r\n";
            fwrite(text, 1, sizeof(text) - 1, f);
            fclose(f);
        }
    }
    // Upgrades from older builds.
    EnsureKey(ini, L"screen", L"flip_vertical", L"0");
    EnsureKey(ini, L"screen", L"auto_fit", L"0");
    EnsureKey(ini, L"media", L"app_filter", L"spotify");
    EnsureKey(ini, L"radio", L"cover_lookup", L"1");
    EnsureKey(ini, L"radio", L"extra_sources", L"1");
    EnsureKey(ini, L"touch", L"enabled", L"1");
    EnsureKey(ini, L"nowplaying", L"enabled", L"1");
    EnsureKey(ini, L"nowplaying", L"url", L"http://127.0.0.1:9863");
    EnsureKey(ini, L"nowplaying", L"poll_ms", L"1000");
    EnsureKey(ini, L"nowplaying", L"lyrics", L"1");
    EnsureKey(ini, L"nowplaying", L"translation", L"1");
    EnsureKey(ini, L"nowplaying", L"offset_ms", L"130");
    WritePrivateProfileStringW(L"beta", L"touch", nullptr, ini.c_str());
    WritePrivateProfileStringW(L"radio", L"stale_ms", nullptr, ini.c_str());
    WritePrivateProfileStringW(L"radio", L"hold_ms", nullptr, ini.c_str());
    DropIfDefault(ini, L"radio", L"pause_after_ms", 2500);
    DropIfDefault(ini, L"radio", L"switch_hold_ms", 600);
    DropIfDefault(ini, L"features", L"force_stage", -1);

    g_settings.flipVertical = GetPrivateProfileIntW(L"screen", L"flip_vertical", 0, ini.c_str()) != 0;
    g_settings.coverLookup = GetPrivateProfileIntW(L"radio", L"cover_lookup", 1, ini.c_str()) != 0;
    g_settings.radioStaleMs = static_cast<int>(GetPrivateProfileIntW(L"radio", L"pause_after_ms", 2500, ini.c_str()));
    g_settings.radioHoldMs = static_cast<int>(GetPrivateProfileIntW(L"radio", L"switch_hold_ms", 600, ini.c_str()));
    g_settings.extraSources = GetPrivateProfileIntW(L"radio", L"extra_sources", 1, ini.c_str()) != 0;
    g_settings.touch = GetPrivateProfileIntW(L"touch", L"enabled", 1, ini.c_str()) != 0;
    g_settings.textureFinder = GetPrivateProfileIntW(L"debug", L"texture_finder", 0, ini.c_str()) != 0;
    g_settings.autoFit = static_cast<int>(GetPrivateProfileIntW(L"screen", L"auto_fit", 1, ini.c_str()));
    g_settings.nowPlaying = GetPrivateProfileIntW(L"nowplaying", L"enabled", 1, ini.c_str()) != 0;
    {
        wchar_t url[512] = {};
        GetPrivateProfileStringW(L"nowplaying", L"url", L"http://127.0.0.1:9863", url, 512, ini.c_str());
        g_settings.nowPlayingUrl = url;
        if (g_settings.nowPlayingUrl.empty()) g_settings.nowPlayingUrl = L"http://127.0.0.1:9863";
    }
    g_settings.nowPlayingPollMs = std::max(250, std::min(5000, static_cast<int>(
        GetPrivateProfileIntW(L"nowplaying", L"poll_ms", 1000, ini.c_str()))));
    g_settings.nowPlayingLyrics = GetPrivateProfileIntW(L"nowplaying", L"lyrics", 1, ini.c_str()) != 0;
    g_settings.nowPlayingTranslation = GetPrivateProfileIntW(L"nowplaying", L"translation", 1, ini.c_str()) != 0;
    g_settings.nowPlayingOffsetMs = std::max(-5000, std::min(5000, static_cast<int>(
        GetPrivateProfileIntW(L"nowplaying", L"offset_ms", 130, ini.c_str()))));

    wchar_t filter[128] = {};
    GetPrivateProfileStringW(L"media", L"app_filter", L"spotify", filter, 128, ini.c_str());
    int n = WideCharToMultiByte(CP_UTF8, 0, filter, -1, nullptr, 0, nullptr, nullptr);
    std::string f(static_cast<size_t>(n > 0 ? n - 1 : 0), '\0');
    if (n > 1) WideCharToMultiByte(CP_UTF8, 0, filter, -1, f.data(), n, nullptr, nullptr);
    for (auto& c : f) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    g_settings.appFilter = f;

    Logf("SETTINGS flip_vertical=%d auto_fit=%d app_filter='%s' cover_lookup=%d touch=%d", g_settings.flipVertical,
         g_settings.autoFit, g_settings.appFilter.c_str(), g_settings.coverLookup, g_settings.touch);
    Logf("SETTINGS nowplaying=%d url='%s' poll_ms=%d lyrics=%d translation=%d offset_ms=%d", g_settings.nowPlaying,
         ToUtf8(g_settings.nowPlayingUrl).c_str(), g_settings.nowPlayingPollMs, g_settings.nowPlayingLyrics,
         g_settings.nowPlayingTranslation, g_settings.nowPlayingOffsetMs);
}

}  // namespace ep
