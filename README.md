[English](README_EN.md) | 简体中文

# Advanced Coach NowPlaying

**CoachNowPlaying 的非官方 Now Playing 定制分支**（unofficial fork of
[CoachNowPlaying](https://github.com/videtess/CoachNowPlaying)）。

适用于《欧洲卡车模拟 2》（Coaches DLC）与 Steam 创意工坊 mod
**CarPlay-Style Infotainment for Coaches** 的插件。

本版本在原版 CoachNowPlaying 的基础上，集成了本机 **Now Playing** 桌面服务：
在车内屏幕显示完整的歌曲信息、封面、歌词和播放进度。

> 原项目：<https://github.com/videtess/CoachNowPlaying>  
> 更早的来源：EtsNowPlaying（作者 jxhnch）<https://github.com/jxhnch/EtsNowPlaying>  
> 本分支基于 CoachNowPlaying v0.3.0。  
> 项目地址：<https://github.com/Zengga/Advanced-Coach-NowPlaying>（GitHub） · <https://gitee.com/Caiji1281/acnp>（Gitee 镜像）

> 本分支为非官方衍生版本，与 CoachNowPlaying 上游作者（videtess、jxhnch）没有隶属或背书关系，
> 不是上游官方版本。项目显示名为 **Advanced Coach NowPlaying**；为兼容已有安装，
> DLL 文件名与配置目录仍沿用 `CoachNowPlaying`。

## 我们完成了什么

- 新增 Now Playing 音乐页面：显示封面、歌名、歌手、专辑、当前歌词、上一句/下一句歌词、翻译歌词、播放进度和播放/暂停状态。
- 歌词随播放进度同步显示，并支持调整歌词显示延迟。
- 地图页的“正在播放”栏也优先显示 Now Playing 服务的歌曲信息。
- 优先使用 Now Playing 服务；服务未运行或没有歌曲时，自动回退到游戏电台或 Windows 媒体。
- 新增 `[nowplaying]` 设置项：启用开关、服务地址、刷新间隔、歌词开关、翻译开关和歌词显示延迟。
- 提供 MSYS2 / MinGW 构建方式。

原版的电台信息、Windows 媒体信息、封面查找、电台台标等功能继续保留。

## 使用前提

- Windows 10/11 x64
- 《欧洲卡车模拟 2》1.62.x，已安装 Coaches DLC
- 已订阅 Steam 创意工坊 mod **CarPlay-Style Infotainment for Coaches**
- 可选：本机运行 **Now Playing** 桌面服务（默认地址 `http://127.0.0.1:9863`）。
  不运行该服务时，插件仍可使用电台和 Windows 媒体信息，但不显示服务提供的歌词。

## 安装

1. 关闭游戏。
2. 删除
   `...\Euro Truck Simulator 2\bin\win_x64\plugins\` 下旧的 `CoachNowPlaying.dll`
   （不要同时保留两个 DLL）。
3. 将本版本的 `CoachNowPlaying.dll` 复制到该 `plugins` 文件夹。
4. 启动游戏，并允许使用第三方插件。
5. 设置文件位于
   `Documents\Euro Truck Simulator 2\CoachNowPlaying\CoachNowPlaying.ini`，
   首次启动时会自动补充 `[nowplaying]` 设置项。

> 本分支的 DLL 文件名和配置目录沿用上游的 `CoachNowPlaying`，不随项目显示名改变，
> 因此可以直接覆盖旧版并保留原有设置。请仍然只保留一个 `CoachNowPlaying.dll`。

## 设置

`CoachNowPlaying.ini` 中新增的 `[nowplaying]` 设置：

| 设置项 | 说明 | 默认值 |
| --- | --- | --- |
| `enabled` | 是否优先使用 Now Playing 服务 | `1` |
| `url` | Now Playing 服务地址 | `http://127.0.0.1:9863` |
| `poll_ms` | 刷新间隔（毫秒），范围 250–5000 | `1000` |
| `lyrics` | 是否显示歌词 | `1` |
| `translation` | 是否显示翻译歌词 | `1` |
| `offset_ms` | 歌词显示延迟（毫秒） | `130` |

## 构建

### Visual Studio / MSVC

```bat
build.bat
```

需要安装 Visual Studio（或 Build Tools），并勾选“使用 C++ 的桌面开发”工作负载。
输出文件：`build\CoachNowPlaying.dll`。

### MSYS2 / MinGW

```bat
build_mingw.bat F:\MSY2
```

`build_mingw.bat` 默认使用 `F:\MSY2`。除 GCC 外，还需要 MSYS2 包
`mingw-w64-x86_64-cppwinrt`：

```text
pacman -S mingw-w64-x86_64-cppwinrt
```

输出文件：`build-mingw\CoachNowPlaying.dll`。

## 版本说明

本分支（Advanced Coach NowPlaying）基于 **CoachNowPlaying v0.3.0**，不是上游最新的 v0.9.0。
上游 v0.9.0 的乘客电视、语音报站、开机动画、车牌等功能，本版本不包含。

## 许可与致谢

原版 CoachNowPlaying 与 EtsNowPlaying 代码采用 MIT 协议，
Copyright (c) 2026 jxhnch，详见 [LICENSE](LICENSE)。
本分支（Advanced Coach NowPlaying）的修改同样以 MIT 协议发布，Copyright (c) 2026 Anny Lin。

`third_party/` 中的第三方组件保留各自的许可，详见
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

本项目与 SCS Software、Apple、Spotify、Deezer、TruckersMP 均无关联。
使用风险由使用者自行承担。
