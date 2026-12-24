# Third-party notices

CoachNowPlaying and its unofficial fork Advanced Coach NowPlaying include the following third-party
code. Their licenses apply to those parts.

| Component | Location | License |
|---|---|---|
| [MinHook](https://github.com/TsudaKageyu/minhook) – x86/x64 API hooking library | `third_party/minhook` | BSD 2-Clause, see `third_party/minhook/LICENSE.txt` |
| SCS Software SDK headers (telemetry plugin interface) | `third_party/scssdk` | MIT-style, see `third_party/scssdk/LICENSE.txt` |
| [C++/WinRT](https://github.com/microsoft/cppwinrt) headers (build-time dependency for the Windows media control APIs) | installed separately in MSYS2 (`mingw-w64-x86_64-cppwinrt`) | MIT |

The plugin additionally uses these Windows components at run time: Direct3D 11, DXGI, Direct2D,
DirectWrite, WIC, WinHTTP, the Windows Runtime media control APIs, and Windows
GDI/USER system DLLs. No other libraries are linked.

The original CoachNowPlaying / EtsNowPlaying code is MIT licensed; see `LICENSE`. Advanced Coach
NowPlaying's modifications are distributed under the same MIT License.
