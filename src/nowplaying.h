#pragma once
#include "common.h"

#include <chrono>
#include <memory>
#include <string>
#include <vector>

namespace ep {

// One timed lyric line (seconds from the start of the track).
struct LyricLine {
    double time = 0.0;
    std::wstring text;
};

struct LyricData {
    std::vector<LyricLine> lines;        // original lyrics (LRC)
    std::vector<LyricLine> translation;  // translated lyrics (LRC), optional
};

// What the local "Now Playing" service reports for its current song. The service (port 9863) has a
// REST API and a WebSocket; the plugin polls the REST endpoints and interpolates the progress itself
// between polls, just like the service's own lyric page does.
struct NowPlayingSnapshot {
    bool active = false;  // the service answered
    bool hasSong = false;
    bool isPaused = false;
    std::string title;
    std::string artist;
    std::string album;
    double duration = 0.0;  // seconds, 0 if unknown
    double position = 0.0;  // seconds at `sampledAt`
    std::chrono::steady_clock::time_point sampledAt{};
    uint64_t trackSerial = 0;  // changes with every new track
    uint64_t coverSerial = 0;  // changes whenever `cover` changes
    std::shared_ptr<const std::vector<uint8_t>> cover;
    std::shared_ptr<const LyricData> lyrics;

    // Position right now, extrapolated while playing.
    double PositionNow() const;
};

void NowPlayingStart();
void NowPlayingStop();
NowPlayingSnapshot NowPlayingGetSnapshot();

}  // namespace ep
