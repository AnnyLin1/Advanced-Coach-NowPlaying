#pragma once
#include "common.h"

namespace ep {

// User settings from <plugin folder>\CoachNowPlaying.ini. Missing keys are added with their defaults.
struct Settings {
    bool flipVertical = false;      // [screen] flip_vertical: the game samples the screen texture upside down
    std::string appFilter = "spotify";  // [media] app_filter: only show media from apps containing this text ("" = any)
    bool coverLookup = true;        // [radio] cover_lookup: look up song covers for radio titles on iTunes
    int radioStaleMs = 2500;        // [radio] pause_after_ms: no stream data for this long = radio paused
    int radioHoldMs = 600;          // [radio] switch_hold_ms: keep the radio screen this long after a stream ends
    bool touch = true;              // [touch] enabled: click the buttons on the screen with the mouse
    int autoFit = 1;                // [screen] auto_fit: 0 off, 1 fit the picture to each truck's display, 2 measure only
    bool extraSources = true;       // [radio] extra_sources: use the optional CoachNowPlaying.sources.ini
    bool textureFinder = false;     // [debug] texture_finder: developer tool (Ctrl+Shift+F6..F9), not in the default ini
    // Local "Now Playing" service (port 9863): takes priority over radio and SMTC media when it has a song.
    bool nowPlaying = true;         // [nowplaying] enabled
    std::wstring nowPlayingUrl = L"http://127.0.0.1:9863";  // [nowplaying] url
    int nowPlayingPollMs = 1000;    // [nowplaying] poll_ms
    bool nowPlayingLyrics = true;   // [nowplaying] lyrics
    bool nowPlayingTranslation = true;  // [nowplaying] translation
    int nowPlayingOffsetMs = 130;   // [nowplaying] offset_ms (lyrics display delay)
};

void LoadSettings(const std::wstring& dir);
const Settings& GetSettings();

}  // namespace ep
