@echo off
rem Builds CoachNowPlaying.dll with the MSYS2/MinGW toolchain (no Visual Studio needed).
rem Usage: build_mingw.bat [path\to\msys2-root]
rem Default MSYS2 root is F:\MSY2. Needs mingw-w64-x86_64-cppwinrt in addition to gcc:
rem   pacman -S mingw-w64-x86_64-cppwinrt
setlocal EnableDelayedExpansion
set "MSYS2=%~1"
if not defined MSYS2 set "MSYS2=F:\MSY2"
set "PATH=%MSYS2%\mingw64\bin;%MSYS2%\usr\bin;%PATH%"
set "OUT=build-mingw"
if not exist "%OUT%" mkdir "%OUT%"
set "CFLAGS=-std=c++20 -O2 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX -D_CRT_SECURE_NO_WARNINGS"
set "INC=-Isrc -Ithird_party\scssdk\include -Ithird_party\minhook\include"
if not exist "%MSYS2%\mingw64\include\winrt\Windows.Media.Control.h" (
  echo Missing C++/WinRT headers. Install them in MSYS2 with:
  echo   pacman -S mingw-w64-x86_64-cppwinrt
  exit /b 1
)

for %%f in (src\*.cpp) do (
  if /I not "%%~nxf"=="engine_hooks.cpp" (
    echo CC %%~nxf
    g++ %CFLAGS% -c "%%f" %INC% -o "%OUT%\%%~nf.o" || exit /b 1
  )
)
for %%f in (buffer.c hook.c trampoline.c hde\hde64.c) do (
  echo CC %%f
  gcc -O2 -c "third_party\minhook\src\%%f" -Ithird_party\minhook\include -Ithird_party\minhook\src -o "%OUT%\mh_%%~nf.o" || exit /b 1
)
echo LINK CoachNowPlaying.dll
if exist "%OUT%\objs.rsp" del "%OUT%\objs.rsp"
for %%f in ("%OUT%\*.o") do echo "%%~ff">>"%OUT%\objs.rsp"
g++ -shared -static -static-libgcc -static-libstdc++ -o "%OUT%\CoachNowPlaying.dll" "@%OUT%\objs.rsp" src\exports.def ^
  -ld3d11 -ldxgi -ld2d1 -ldwrite -lwindowscodecs -lwinhttp -lws2_32 -lwindowsapp -lshell32 -lole32 -loleaut32 -luuid -lgdi32 -lwinmm || exit /b 1
echo Built: %~dp0%OUT%\CoachNowPlaying.dll
