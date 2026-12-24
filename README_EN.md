English | [简体中文](README.md)

# Advanced Coach NowPlaying

**Unofficial Now Playing fork of [CoachNowPlaying](https://github.com/videtess/CoachNowPlaying).**

An add-on plugin for *Euro Truck Simulator 2* (Coaches DLC) and the Steam Workshop mod
**CarPlay-Style Infotainment for Coaches**.

This fork builds on the original CoachNowPlaying and integrates the local **Now Playing**
desktop service: the in-game screen shows full song information, cover art, lyrics and
playback progress.

> Upstream project: <https://github.com/videtess/CoachNowPlaying>  
> Earlier origin: EtsNowPlaying by jxhnch <https://github.com/jxhnch/EtsNowPlaying>  
> This fork is based on CoachNowPlaying v0.3.0.  
> Project: <https://github.com/Zengga/Advanced-Coach-NowPlaying> (GitHub) · <https://gitee.com/Caiji1281/acnp> (Gitee mirror)

> This is an unofficial derivative. It is not affiliated with or endorsed by the
> CoachNowPlaying upstream authors (videtess, jxhnch), and it is not an official upstream
> release. The project is displayed as **Advanced Coach NowPlaying**; for compatibility with
> existing installations, the DLL filename and config folder still use `CoachNowPlaying`.

## What we added

- New Now Playing music page: cover art, song title, artist, album, current lyric, previous
  and next lyric, translated lyric, playback progress and play/pause state.
- Lyrics stay in sync with playback progress; the lyric display delay is adjustable.
- The "now playing" bar on the map page also prefers the song information from the Now
  Playing service.
- The Now Playing service is used first; when the service is not running or has no song, the
  plugin falls back to the in-game radio or Windows media.
- New `[nowplaying]` settings: enable switch, service address, refresh interval, lyrics
  switch, translation switch and lyric display delay.
- MSYS2 / MinGW build support.

The original radio information, Windows media information, cover lookup and station logos
are still available.

## Requirements

- Windows 10/11 x64
- Euro Truck Simulator 2 1.62.x with the Coaches DLC installed
- Steam Workshop mod **CarPlay-Style Infotainment for Coaches** subscribed
- Optional: the local **Now Playing** desktop service running (default
  `http://127.0.0.1:9863`). Without it, the plugin still works with radio and Windows media
  information, but does not show the lyrics provided by the service.

## Installation

1. Close the game.
2. Delete any old `CoachNowPlaying.dll` under
   `...\Euro Truck Simulator 2\bin\win_x64\plugins\` (do not keep two DLLs).
3. Copy this version's `CoachNowPlaying.dll` into that `plugins` folder.
4. Start the game and allow third-party plugins.
5. Settings are stored in
   `Documents\Euro Truck Simulator 2\CoachNowPlaying\CoachNowPlaying.ini`;
   the `[nowplaying]` section is added automatically on first start.

> The DLL filename and config folder keep the upstream `CoachNowPlaying` name and do not
> follow the project display name. You can therefore overwrite an older version and keep your
> existing settings. Still keep only one `CoachNowPlaying.dll`.

## Settings

New `[nowplaying]` settings in `CoachNowPlaying.ini`:

| Setting | Description | Default |
| --- | --- | --- |
| `enabled` | Prefer the Now Playing service | `1` |
| `url` | Now Playing service address | `http://127.0.0.1:9863` |
| `poll_ms` | Refresh interval (ms), 250–5000 | `1000` |
| `lyrics` | Show lyrics | `1` |
| `translation` | Show translated lyrics | `1` |
| `offset_ms` | Lyric display delay (ms) | `130` |

## Building

### Visual Studio / MSVC

```bat
build.bat
```

Requires Visual Studio (or Build Tools) with the "Desktop development with C++" workload.
Output: `build\CoachNowPlaying.dll`.

### MSYS2 / MinGW

```bat
build_mingw.bat F:\MSY2
```

`build_mingw.bat` uses `F:\MSY2` by default. Besides GCC, the MSYS2 package
`mingw-w64-x86_64-cppwinrt` is required:

```text
pacman -S mingw-w64-x86_64-cppwinrt
```

Output: `build-mingw\CoachNowPlaying.dll`.

## Version notes

This fork (Advanced Coach NowPlaying) is based on **CoachNowPlaying v0.3.0**, not on the
latest upstream v0.9.0. The passenger TV, voice announcements, start-up animation, number
plate and other features of upstream v0.9.0 are not included.

## License and credits

The original CoachNowPlaying and EtsNowPlaying code is MIT licensed,
Copyright (c) 2026 jxhnch; see [LICENSE](LICENSE).
Modifications in this fork (Advanced Coach NowPlaying) are released under the same MIT
License, Copyright (c) 2026 Anny Lin.

Third-party components under `third_party/` keep their own licenses; see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with SCS Software, Apple, Spotify, Deezer or TruckersMP.
Use at your own risk.
