[English](README.md) | [简体中文](README_ZH.md) | Deutsch

# Advanced Coach Now Playing

Ein Zusatz-Plugin für *Euro Truck Simulator 2* (Coaches-DLC) und den Steam-Workshop-Mod
**CoachNowPlaying · Coach CarPlay — 高级客车 CarPlay**.

Das Plugin bindet den lokalen Desktop-Dienst Now Playing ein
([GitHub](https://github.com/Widdit/now-playing-service) · [Gitee](https://gitee.com/widdit/now-playing)):
Der Bildschirm im Fahrzeug zeigt vollständige Titelinformationen, Cover, Liedtexte und
den Wiedergabefortschritt.

![Now Playing-Seite](docs/now-playing.jpg)

> Projekt: [GitHub](https://github.com/Zengga/Advanced-Coach-NowPlaying) · [Gitee](https://gitee.com/Caiji1281/acnp)

## Was wir hinzugefügt haben

- Neue Musikseite „Now Playing“: Cover, Titel, Interpret, Album, aktuelle Textzeile,
  vorherige und nächste Textzeile, übersetzte Textzeile, Wiedergabefortschritt sowie
  Wiedergabe-/Pausenzustand.
- Der Text läuft synchron zum Wiedergabefortschritt; die Anzeigeverzögerung ist einstellbar.
- Die Leiste „Now Playing“ auf der Kartenansicht bevorzugt ebenfalls die Titelinformationen
  des Now Playing-Dienstes.
- Der Now Playing-Dienst wird zuerst verwendet; läuft er nicht oder ist kein Titel vorhanden,
  greift das Plugin auf das Radio im Spiel oder auf Windows-Medien zurück.
- Neue `[nowplaying]`-Einstellungen: Aktivierungsschalter, Dienstadresse,
  Aktualisierungsintervall, Textschalter, Übersetzungsschalter und Anzeigeverzögerung.
- Build-Unterstützung für MSYS2 / MinGW.

Radioinformationen, Windows-Medieninformationen, Cover-Suche und Senderlogos bleiben verfügbar.

## Voraussetzungen

- Windows 10/11 x64
- Euro Truck Simulator 2 1.62.x mit installiertem Coaches-DLC
- Abonnierter Steam-Workshop-Mod **CoachNowPlaying · Coach CarPlay — 高级客车 CarPlay**
- Optional: der lokale Now Playing-Desktopdienst läuft (Standard `http://127.0.0.1:9863`;
  [GitHub](https://github.com/Widdit/now-playing-service) ·
  [Gitee](https://gitee.com/widdit/now-playing)).
  Ohne ihn funktioniert das Plugin weiterhin mit Radio- und Windows-Medieninformationen,
  zeigt aber keine Liedtexte des Dienstes an.

## Installation

1. Das Spiel schließen.
2. Eine alte `CoachNowPlaying.dll` unter
   `...\Euro Truck Simulator 2\bin\win_x64\plugins\` löschen (nicht zwei DLLs behalten).
3. Die `CoachNowPlaying.dll` dieser Version in diesen `plugins`-Ordner kopieren.
4. Das Spiel starten und Drittanbieter-Plugins erlauben.
5. Die Einstellungen liegen in
   `Documents\Euro Truck Simulator 2\CoachNowPlaying\CoachNowPlaying.ini`;
   der Abschnitt `[nowplaying]` wird beim ersten Start automatisch ergänzt.

> Die DLL-Datei und der Konfigurationsordner behalten den Namen `CoachNowPlaying` und folgen
> nicht dem Anzeigenamen des Projekts. Daher kann eine ältere Version direkt überschrieben
> werden, wobei die vorhandenen Einstellungen erhalten bleiben. Es darf trotzdem nur eine
> `CoachNowPlaying.dll` vorhanden sein.

## Einstellungen

Neue `[nowplaying]`-Einstellungen in `CoachNowPlaying.ini`:

| Einstellung | Beschreibung | Standard |
| --- | --- | --- |
| `enabled` | Now Playing-Dienst bevorzugen | `1` |
| `url` | Adresse des Now Playing-Dienstes | `http://127.0.0.1:9863` |
| `poll_ms` | Aktualisierungsintervall (ms), 250–5000 | `1000` |
| `lyrics` | Liedtexte anzeigen | `1` |
| `translation` | Übersetzte Liedtexte anzeigen | `1` |
| `offset_ms` | Anzeigeverzögerung der Liedtexte (ms) | `130` |

## Bauen

### Visual Studio / MSVC

```bat
build.bat
```

Erfordert Visual Studio (oder Build Tools) mit der Workload „Desktopentwicklung mit C++“.
Ausgabe: `build\CoachNowPlaying.dll`.

### MSYS2 / MinGW

```bat
build_mingw.bat F:\MSY2
```

`build_mingw.bat` verwendet standardmäßig `F:\MSY2`. Neben GCC ist das MSYS2-Paket
`mingw-w64-x86_64-cppwinrt` erforderlich:

```text
pacman -S mingw-w64-x86_64-cppwinrt
```

Ausgabe: `build-mingw\CoachNowPlaying.dll`.

## Lizenz und Danksagung

Der Originalcode von CoachNowPlaying und EtsNowPlaying steht unter der MIT-Lizenz,
Copyright (c) 2026 jxhnch; siehe [LICENSE](LICENSE).
Die Änderungen in diesem Projekt (Advanced Coach Now Playing) stehen ebenfalls unter der
MIT-Lizenz, Copyright (c) 2026 Anny Lin.

Danke an den Now Playing-Desktopdienst für die Schnittstellen für Titelinformationen,
Liedtexte und Cover:
[GitHub](https://github.com/Widdit/now-playing-service) · [Gitee](https://gitee.com/widdit/now-playing).

Die Drittanbieter-Komponenten unter `third_party/` behalten ihre eigenen Lizenzen; siehe
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Dieses Projekt steht in keiner Verbindung zu SCS Software, Apple, Spotify, Deezer oder
TruckersMP. Die Nutzung erfolgt auf eigenes Risiko.
