# CoachNowPlaying — Now Playing service fork

A modified fork of **CoachNowPlaying v0.3.0** for *Euro Truck Simulator 2* (Coaches DLC) and the
Steam Workshop mod **"CarPlay-Style Infotainment for Coaches"**.

This fork adds the local **Now Playing** desktop service as the primary music source, with
cover art, synced lyrics, translated lyrics, and millisecond playback progress. It keeps the
original radio / Windows SMTC fallback paths.

> Upstream project: <https://github.com/videtess/CoachNowPlaying>  
> Based on EtsNowPlaying by jxhnch: <https://github.com/jxhnch/EtsNowPlaying>  
> Upstream v0.3.0 was used as the base for this fork.

## What this fork adds

- **Now Playing service is preferred** when it is running and reports a song:
  - `GET /api/query` — track metadata and player state
  - `GET /api/query/progress` — playback position in milliseconds
  - `GET /api/lyric` — LRC lyrics, translated lyrics and karaoke data
  - Local HTTP calls bypass the system proxy (`noProxy`), so a local proxy cannot break it.
- **Fourth page** shows cover, title, artist, album, last/current/next lyric line, translation,
  progress bar, and playing/paused status. Lyrics advance on a local clock between polls; the
  display offset defaults to `130 ms` (same as the service's own page).
- **Map page now-playing bar** also prefers the Now Playing service (title, artist, cover).
- **Fallback order**: Now Playing service → in-game radio → Windows SMTC media → idle. If the
  service stops or has no song, the original behavior returns automatically.
- **`[nowplaying]` INI section** (added automatically):
  - `enabled` — use the service first (default `1`)
  - `url` — service base URL (default `http://127.0.0.1:9863`)
  - `poll_ms` — polling interval, 250–5000 (default `1000`)
  - `lyrics` — fetch synced lyrics (default `1`)
  - `translation` — show translated lyrics when available (default `1`)
  - `offset_ms` — lyric display delay in milliseconds (default `130`)
- **MinGW build support**: `build_mingw.bat`, a stub for the unused MSVC-only engine hooks, and
  small GCC compatibility fixes. The resulting DLL statically links the MinGW/GCC runtime.

LRC parsing supports `[mm:ss]`, `[mm:ss.xx]`, `[mm:ss.xxx]` and multiple timestamps per line.
`[offset]` metadata tags are ignored, as is karaoke QRC text.

## Important version note

This is a **v0.3.0-based fork**, not the current upstream v0.9.0. Upstream v0.9.0 has additional
features that are not present here (passenger TV, stop announcements, start-up animation,
number plate, next-stop card, etc.), and upstream newer versions are radio-only. If you want the
fork to become a general-purpose replacement for current CoachNowPlaying, port these changes on
top of the desired upstream version first.

## Requirements

- Windows 10/11 x64
- ETS2 1.62.x with the Coaches DLC
- The Steam Workshop mod **CarPlay-Style Infotainment for Coaches** (the UI pages live in that
  mod; this plugin replaces their placeholder textures)
- Optional: local **Now Playing** service on `http://127.0.0.1:9863` for lyrics and precise
  progress. Without it the plugin falls back to radio/SMTC and shows no service lyrics.

## Build

### Visual Studio / MSVC

```bat
build.bat
```

Requires Visual Studio (or Build Tools) with "Desktop development with C++". Output:
`build\CoachNowPlaying.dll`.

### MSYS2 / MinGW

```bat
build_mingw.bat F:\MSY2
```

`build_mingw.bat` defaults to `F:\MSY2`. It needs the MSYS2 package
`mingw-w64-x86_64-cppwinrt` in addition to GCC:

```text
pacman -S mingw-w64-x86_64-cppwinrt
```

The script compiles every `src/*.cpp` except the MSVC-only `engine_hooks.cpp` and uses
`engine_hooks_mingw.cpp` (the CarPlay texture path does not install game-code hooks). MSVC uses
the real `engine_hooks.cpp`. Output: `build-mingw\CoachNowPlaying.dll`.

## Install

1. Close the game.
2. Remove the old `CoachNowPlaying.dll` from
   `...\Euro Truck Simulator 2\bin\win_x64\plugins\` (do not keep both DLLs).
3. Copy this fork's `CoachNowPlaying.dll` there. The plugin folder may also need
   `CoachNowPlaying_piper\` if you use upstream voice announcements; this v0.3.0 fork does not
   use it.
4. Start the game and allow third-party plugins.
5. The settings file is still:
   `Documents\Euro Truck Simulator 2\CoachNowPlaying\CoachNowPlaying.ini`.
   The new `[nowplaying]` keys are added automatically on first start.

## License and credits

Original CoachNowPlaying and EtsNowPlaying code is MIT licensed, Copyright (c) 2026 jxhnch;
see [LICENSE](LICENSE). This fork's modifications are Copyright (c) 2026 Anny Lin and
distributed under the same MIT License.

Third-party components bundled in `third_party/` keep their own licenses; see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). The MinGW build additionally uses C++/WinRT
headers (MIT) from MSYS2 at build time; they are not included in this repository.

CoachNowPlaying is not affiliated with SCS Software, Apple, Spotify, Deezer or TruckersMP.
Use at your own risk.

## 中文摘要

- 基于 CoachNowPlaying v0.3.0 的完整插件源码，保留原 MIT 协议和版权声明。
- 新增本机 Now Playing 服务优先：歌名、歌手、专辑、封面、歌词、翻译、毫秒进度。
- 支持 `[nowplaying]` 配置：服务地址、轮询间隔、歌词/翻译开关、歌词偏移。
- 地图页 Now Playing 条同样优先使用该服务。
- 服务不可用时自动回退到原电台 / SMTC 逻辑。
- 提供 MSYS2 MinGW 构建脚本；CarPlay 模式下不安装游戏代码 hook。
- 注意：不是上游最新 v0.9.0；上游新版功能不会自动拥有。
