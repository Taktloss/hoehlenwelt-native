<div align="center">

# Die Höhlenwelt-Saga – nativ

**„Die Höhlenwelt-Saga – Der leuchtende Kristall“ (Software 2000, 1994)
als echtes Programm für Windows, Linux und macOS – ohne DOSBox.**

![Startmenü](docs/images/startmenue.png)

</div>

`hwsaga` ist ein vollständiger Nachbau des Spielprogramms `HW.EXE` in C++. Du spielst das
Original mit allen Räumen, Dialogen, Zwischensequenzen, der CD-Musik und dem Erzähler, vom Intro
bis zum Ende. Dazu kommen ein Startmenü im Stil des Spiels, Fenster- und Vollbildmodus in
beliebiger Größe und optionale Bildfilter.

Die Spieldaten sind **nicht** enthalten: Du brauchst die Original-CD oder ein Abbild davon.

<p align="center">
  <img src="docs/images/raumschiff.png" width="49%" alt="Ein Raum im Spiel">
  <img src="docs/images/gericht.png" width="49%" alt="Ein Dialog">
</p>

## Auf einen Blick

* **Das ganze Spiel, nativ:** Der gesamte Code von `HW.EXE` (810 Funktionen) ist in C++ neu
  geschrieben und beim Portieren automatisch gegen das Original geprüft. Spielstände sind mit
  der DOS-Version austauschbar.
* **Einfach starten:** CD-Abbild (`HW.CUE`) auf das Programm ziehen oder im Startmenü wählen.
  Keine Installation, kein `INSTALL.EXE`, kein DOS.
* **Startmenü und Einstellungen im Spiel (F10)**, mit Maus oder Tasten und mit den Bildern des
  Spiels.
* **Moderne Darstellung, alles optional:** 1- bis 4-fache Fenstergröße, Vollbild, Bildfilter
  (aus, weich, xbr, Röhrenmonitor) und Figuren in voller Auflösung, umschaltbar mit F6–F8
  und F11.
* **Klickbare Stellen zeigen (F12)**: hebt hervor, was du in einem Raum anklicken
  kannst, solange du die Taste hältst oder dauerhaft.
* **Ton wie auf der CD:** CD-Audio-Musik, Erzähler und Sound-Blaster-Effekte. Ohne
  CD-Audiospuren spielt die AdLib-Fassung der Musik über einen eingebauten FM-Synthesizer.
  Wahlweise auch die General-MIDI-Fassung mit einem SoundFont deiner Wahl.

## Schnellstart

1. Paket für dein System von der [Release-Seite](../../releases/latest) laden und entpacken.
2. Starten:
   * **Windows:** `hwsaga.exe` doppelklicken, oder `HW.CUE` auf `hwsaga.exe` ziehen.
   * **Linux:** `./hwsaga/hwsaga`, oder `./hwsaga/hwsaga /pfad/zu/HW.CUE`
     (läuft ab Ubuntu 22.04 bzw. glibc 2.35).
   * **macOS:** selbst bauen (siehe unten), dann `Hoehlenwelt-Saga.app` starten.
3. Im Startmenü **Spieldaten wählen**, dein CD-Abbild angeben und dann **Spielen**.

Beim ersten Start werden die Spieldateien (ca. 63 MB) einmal ins Benutzerverzeichnis entpackt.
Danach merkt sich das Programm das Spiel und deine Einstellungen.

## Was du brauchst

Am besten ein Abbild der Spiel-CD als **`HW.CUE` + `HW.BIN`**. Nur damit bekommst du die
CD-Musik, den Intro-Ton und den Erzähler. Die Abbild-Dateien können auch anders heißen, es
zählt die `.cue`-Datei.

Alternativ geht ein Ordner mit den Dateien der CD (`HW.EXE`, `HW.001` … `HW.015`, `SAVE.001`).
Liegen die CD-Audiospuren als `track02.wav` … `track28.wav` (oder `trackNN.cdr` von `bchunk`)
im selben Ordner, gibt es auch CD-Musik und Sprache. Sonst spielt die AdLib-Musik des Spiels.

## Starten im Detail

* **Linux:** `./hwsaga /pfad/zu/HW.CUE`
* **Windows:** `HW.CUE` auf `hwsaga.exe` ziehen, oder `hwsaga.exe C:\Spiele\Hoehlenwelt\HW.CUE`
* **macOS:** `Hoehlenwelt-Saga.app` starten. Wenn das Spiel nicht gefunden wird, `HW.CUE` ins
  Fenster ziehen.

Ohne Angabe sucht das Programm an diesen Stellen:

1. das zuletzt benutzte Spiel,
2. der Ordner des Programms und dessen Unterordner `HW`,
3. bei macOS der Ordner, in dem die `.app` liegt,
4. das aktuelle Verzeichnis.

Findet es nichts, bietet das Startmenü **Spieldaten wählen** an; du kannst das CD-Abbild oder
`HW.EXE` auch in das Fenster ziehen.

### Startmenü

Ohne Spiel auf der Kommandozeile erscheint zuerst das Startmenü, immer im Fenster. Logo,
Hintergrund und Steinrahmen kommen aus deinen Spieldateien; ohne sie ist es schlicht blau.

* **Spielen** startet das Spiel. Solange keine Spieldaten da sind, steht dort **Spieldaten
  wählen**: ein Dateidialog für das CD-Abbild (`HW.CUE`) oder `HW.EXE` im Ordner mit den
  Spieldateien. Hineinziehen ins Fenster geht auch. Unter Linux braucht der Dialog `kdialog`
  oder `zenity`.
* **Einstellungen**
  * *Bild:* im Vollbild spielen, Fenstergröße (1- bis 4-fach, nur was auf den Bildschirm passt),
    leerer Streifen unten (weg, oder wie im Original = `--keep-strip`),
    Bildfilter (aus, weich, glatte Kanten = `xbr`, Röhrenmonitor = `crt`, siehe unten) und Figuren
    (wie im Original, fein = `--hires-sprites`, fein und weich = `--hires-soft`)
  * *Spiel:* Musik (von der CD, AdLib, MIDI mit einem SoundFont, siehe unten, oder aus),
    klickbare Stellen zeigen (= `--show-spots`) und ob das Startmenü erscheint (wieder zeigen mit `--launcher`)
  * *Tasten:* die Tasten im Spiel

  ![Einstellungen](docs/images/einstellungen.png)

* **Spieldaten** zeigt, welches Spiel gewählt ist, wechselt es und öffnet den Ordner mit den
  Spielständen.

Bedienung mit der Maus (Rechtsklick auf eine Einstellung: ein Wert zurück) oder mit Pfeiltasten,
Enter, Esc und Q/E für die Seiten. Die Auswahl steht in `settings.ini` (siehe unten) und gilt
auch für spätere Starts ohne Menü. Optionen auf der Kommandozeile haben Vorrang.

Schneller geht es mit den Schnelltasten **F6** (Bildfilter), **F7** (Figuren), **F8**
(Fenstergröße), **F11** (Vollbild) und **F12** (klickbare Stellen): Die Änderung ist sofort im Bild zu sehen, ein kleiner
Hinweis oben nennt die neue Einstellung, und sie wird gespeichert.

Im Spiel öffnet **F10** dieselben Einstellungen (ohne die Spielauswahl) über dem Spielbild. Das
Spiel und die Musik halten an, solange sie offen sind. Änderungen wirken sofort und werden
gespeichert; Esc oder F10 kehrt ins Spiel zurück. **Spiel beenden** bietet an,
vorher zu speichern (als QUICK-SAVE, wie F2). Musik ausschalten wirkt sofort, eine andere
Musik (CD, AdLib oder MIDI) erst beim nächsten Start.

Beim ersten Start mit einem CD-Abbild werden die Spieldateien (ca. 63 MB) in das
Benutzerverzeichnis entpackt. Die Musik wird direkt aus dem Abbild gelesen.

### Optionen

| Option | Wirkung |
|---|---|
| `--fullscreen` | Vollbild (umschalten mit Alt+Enter) |
| `--scale N` | Fenstergröße N × 640×400 (Standard 2), mit `--keep-strip` N × 640×480 |
| `--keep-strip` | den leeren Streifen unter dem Bild behalten. Das Spiel läuft in 640×480, zeichnet aber nur die oberen 400 Zeilen; ohne die Option füllt das Bild die ganze Höhe |
| `--show-spots` | klickbare Stellen zeigen (im Spiel mit F12 umschalten) |
| `--filter NAME` | Bildfilter (siehe unten): `nearest` (Standard), `linear`, `xbr`, `crt`, `xbr+crt` |
| `--smooth` | weiche statt pixelgenauer Skalierung, wie `--filter linear` |
| `--music QUELLE` | `cd` (Standard; ohne Audiospuren `adlib`), `adlib`, `midi` oder `none` |
| `--soundfont DATEI` | SoundFont (`.sf2`) für die MIDI-Musik, schaltet sie ein |
| `--no-music` | Musik aus, wie `--music none` |
| `--hires-sprites` | den Helden in der Ferne in Fensterauflösung zeichnen (siehe unten) |
| `--hires-soft` | mit `--hires-sprites`: Figuren mit weichen Kanten im Stil von `xbr` |
| `--launcher` | Startmenü zeigen, auch wenn ein Spiel angegeben ist oder das Menü abgeschaltet ist |
| `--no-launcher` | ohne Startmenü starten |
| `--version` | Version ausgeben |

### MIDI-Musik mit SoundFont

Das Spiel hat neben der CD- und der AdLib-Fassung eine eigene General-MIDI-Fassung seiner
Musik, mit Klavier, Streichern, Flöten und Schlagzeug statt FM-Klängen. Gespielt wird sie mit
einem eingebauten Sample-Synthesizer, der die Instrumente aus einer **SoundFont-Datei
(`.sf2`)** nimmt. Eine solche Datei liegt nicht bei; gut geeignet und frei ist zum Beispiel
*FluidR3_GM.sf2* (ca. 140 MB, unter Linux meist als Paket `fluid-soundfont-gm` bzw.
`fluidsynth-soundfont-gm`).

So kommt die Musik ins Spiel:

* die `.sf2`-Datei ins **Startmenü ziehen** – damit ist auch gleich „Musik: MIDI“ gewählt,
* oder sie neben `hwsaga` / `hwsaga.exe` oder in den Ordner mit `settings.ini` legen (siehe
  unten) und unter **Musik** „MIDI“ wählen,
* oder `--soundfont DATEI` auf der Kommandozeile.

Unter Linux findet das Programm einen installierten SoundFont aus `/usr/share/soundfonts` oder
`/usr/share/sounds/sf2` auch von selbst. Der Menüpunkt „MIDI“ erscheint nur, wenn ein
SoundFont gefunden wurde. Die MT-32-Fassung der Musik ist nicht angeschlossen: Sie klingt nur mit
einem echten Roland MT-32 (oder dessen ROMs) richtig.

### Bildfilter

| Filter | Wirkung |
|---|---|
| `nearest` | kein Filter: scharfe Pixel, das Bild wird nur vergrößert (Standard) |
| `linear` | weich gezeichnete Vergrößerung |
| `xbr` | Kantenglättung für Pixelgrafik: schräge Kanten und Rundungen werden geglättet, Flächen bleiben scharf |
| `crt` | Röhrenmonitor: Scanlines und eine leichte RGB-Maske |
| `xbr+crt` | beides zusammen |

`xbr` und `crt` rechnen das Bild auf der CPU um das `--scale`-Fache (2 bis 6) hoch. Den Rest bis
zur Fenstergröße skaliert die Grafikkarte weich. Am schönsten wirkt es, wenn das Fenster genau
`--scale`-mal so groß ist wie das Spielbild, also z. B. `--scale 3 --filter xbr` ohne Vollbild.
Gefiltert wird nur, wenn sich das Bild geändert hat, verteilt auf mehrere Threads.

### Held in voller Auflösung

Läuft der Held in die Tiefe, verkleinert ihn das Original, indem es Zeilen und Spalten
weglässt. Mit `--hires-sprites` (ab `--scale 2`) zeichnet `hwsaga` ihn stattdessen in
Fensterauflösung aus dem unverkleinerten Sprite neu: gleichmäßige Proportionen, keine fehlenden
Streifen. Was vor ihm steht, verdeckt ihn weiterhin genau wie im Spiel. Das gilt für alle so
verkleinerten Figuren und lässt sich mit jedem Bildfilter kombinieren, z. B.
`--scale 3 --filter xbr --hires-sprites`.

Standardmäßig bleiben die Pixel der Figur dabei scharf. Zu `--filter xbr` passt
`--hires-soft` besser: Die Figur wird dann selbst mit `xbr` geglättet, mit runden statt
treppenförmigen Kanten wie der Hintergrund.

## Bedienung (wie im Original)

| Eingabe | Wirkung |
|---|---|
| Linksklick | Hingehen bzw. Standardaktion |
| Rechtsklick auf ein Objekt | Verb-Menü; dann mit Linksklick ein Verb wählen |
| Maus an den oberen Rand | Inventarleiste, Karte, Hauptmenü |
| F5 | Spielmenü: Laden, Speichern, Lautstärke, Textgeschwindigkeit, Beenden |
| F2 | Schnellspeichern |
| F9 | Weltkarte (sobald im Spiel freigeschaltet) |
| Esc / Klick | Intro und Zwischensequenzen überspringen |
| Alt+Enter | Vollbild ein/aus |
| F10 | Einstellungen (nicht im Original, siehe Startmenü); das Spiel hält solange an |
| F6 / Shift+F6 | Bildfilter weiter / zurück, sofort sichtbar (nicht im Original) |
| F7 | Figuren: wie im Original, fein, fein und weich |
| F8 | Fenstergröße 1- bis 4-fach |
| F11 | Vollbild ein/aus (wie Alt+Enter) |
| F12 | Klickbare Stellen: gedrückt halten zeigt sie kurz, antippen schaltet sie ein/aus (nicht im Original) |

### Neuen Spielstand anlegen

1. F5 drücken.
2. Das Symbol „Diskette mit Pfeil nach links“ anklicken.
3. Die leere rote Zeile anklicken.
4. Namen tippen und mit Enter bestätigen.
5. „ok“ anklicken.

## Wo liegen Spielstände und Einstellungen?

| System | Pfad |
|---|---|
| Linux | `~/.local/share/hwsaga/hoehlenwelt/save/` |
| Windows | `%APPDATA%\hwsaga\hoehlenwelt\save\` |
| macOS | `~/Library/Application Support/hwsaga/hoehlenwelt/save/` |

Spielstände sind die originalen Dateien `SAVE.NNN` und mit der DOS-Version austauschbar.
`settings.ini` (eine Ebene höher, neben `save/`) enthält die Auswahl aus dem Startmenü,
auch den gewählten SoundFont (`soundfont=`).
`HW.CFG` enthält Lautstärken und Textgeschwindigkeit. `HW.WSA` erzeugt das Programm selbst.
Die beiden Dateien legt im Original `INSTALL.EXE` an, das hier nicht gebraucht wird.

## Lizenz

Der Quelltext dieses Ports steht unter der **GNU General Public License, Version 3** (siehe
[`LICENSE`](LICENSE)).

Das gilt **nicht** für das Spiel selbst: *Die Höhlenwelt-Saga* und alle ihre Daten – Grafiken,
Musik, Texte, Sprachaufnahmen und `HW.EXE` – gehören ihren Rechteinhabern. Sie sind nicht Teil
dieses Repositorys und der Pakete; zum Spielen brauchst du eine eigene CD. Die Bildschirmfotos
in `docs/images/` zeigen Grafiken des Spiels und dienen nur der Beschreibung dieses Ports.

## Fremdcode

Außer SDL2 (zlib-Lizenz) enthält das Programm keinen fremden Code. Die Schrift der Menüs ist
*Noto Serif* (SIL Open Font License 1.1, `src/menufont-OFL.txt`), als Bilder eingebettet mit
`tools/make_font.py`. Der FM-Synthesizer
(`src/opl.*`) ist nach dem dokumentierten Verhalten des YM3812 selbst geschrieben, ohne Code aus
DOSBox, MAME oder Nuked OPL. Der SoundFont-Synthesizer (`src/sf2.*`) folgt der
SoundFont-2.01-Spezifikation, ohne Code aus FluidSynth oder TinySoundFont; sein Hall hat den
Aufbau des gemeinfreien Freeverb (Kamm- und Allpassfilter nach Schroeder). Der Filter `xbr` folgt der
Idee von Hyllians xBR-Algorithmus (Kantenerkennung über gewichtete Farbabstände entlang der
Diagonalen), ist aber eine eigene Umsetzung. Code aus xBRZ (GPLv3), HQx (LGPL) oder den
xBR-Shadern wurde nicht übernommen.

## Selbst bauen

Du brauchst CMake (ab 3.16), einen C++17-Compiler und SDL2.

**Linux**, mit dem SDL2 des Systems:

    sudo apt install cmake g++ libsdl2-dev     # bzw. dnf install cmake gcc-c++ SDL2-devel
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build

**Windows** (Visual Studio 2022) und **macOS** (Xcode Command Line Tools): Mit
`-DHWSAGA_BUNDLE_SDL=ON` lädt CMake SDL 2.30.9 herunter und linkt es statisch. Das Ergebnis ist
eine einzelne `hwsaga.exe` bzw. eine `.app` ohne weitere Abhängigkeiten.

    cmake -S . -B build -DHWSAGA_BUNDLE_SDL=ON
    cmake --build build --config Release

Für eine Universal-App auf macOS zusätzlich `-DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"`
angeben.

`.github/workflows/build.yml` baut alle drei Plattformen in GitHub Actions und legt fertige
Pakete als Artefakte ab. Der Workflow läuft nur, wenn man ihn von Hand startet; auf einem Tag
`vX.Y.Z` gestartet erzeugt er zusätzlich ein Release mit den drei Paketen.

Lokal (Windows per MinGW-w64, Linux in einem Ubuntu-22.04-Container) baut
`tools/release.sh vX.Y.Z` dieselben Pakete und veröffentlicht sie.

## Wie der Port entstanden ist

Ausgangspunkt war eine Laufzeitumgebung, die die originale `HW.EXE` mit einem eingebauten
x86-Interpreter ausführt und DOS und die PC-Hardware nachbildet. Von dort aus wurde das Spiel
Funktion für Funktion in C++ neu geschrieben. Jede neue Funktion lief zunächst parallel zum
Original, und ein Verifier verglich Speicher, Register und Bildschirm danach. Heute ist der
ganze Spielcode nativ: Beim Spielen führt der Interpreter keinen einzigen Befehl mehr aus
(`HWSAGA_NO_INTERP=1` prüft das). Er bleibt im Programm, damit die Regressionstests das Original
zum Vergleich laufen lassen können, vom Betreten jedes Raums bis zum Finale. Vorgehen und
Stand stehen in [PORTING.md](PORTING.md).

Weiter über die eingebaute Nachbildung (C++) laufen die Betriebssystem- und Hardwareseite:

* DOS-Extender (DPMI/RTM) und Speicherverwaltung
* Dateizugriffe
* VESA-Grafik
* Timer, Tastatur und Maus
* Sound Blaster, AdLib, MIDI
* CD-ROM mit CD-Audio

## Aufbau des Quelltexts

| Datei | Inhalt |
|---|---|
| `src/cpu.*` | x86-Interpreter (286-Befehlssatz plus die 386-Erweiterungen, die Borland Pascal 7 nutzt) |
| `src/loader.cpp` | Lader für das NE-Format (16-Bit Protected Mode): Segmente, Selektoren, Relokationen |
| `src/machine.*` | Speicher, Deskriptortabelle, Interrupts, PIC, Zeitbasis, Maus-Callback, Hauptschleife |
| `src/hle.cpp` | Ersatz für die KERNEL/RTM-Importe, DOS (INT 21h), DPMI (INT 31h), VESA, Maus, MSCDEX |
| `src/io.cpp` | Ports: PIT, PIC, Tastaturcontroller, VGA-DAC, DMA, Sound-Blaster-DSP, MPU-401 |
| `src/cdaudio.*` | CUE/BIN-Abbilder, ISO-9660-Entpacker, CD-Audio-Wiedergabe |
| `src/vfs.*` | Zuordnung der DOS-Dateinamen zu Spieldaten- und Spielstandverzeichnis |
| `src/host.*` | SDL2: Fenster, Skalierung, Eingabe, Audio-Mischer |
| `src/launcher.*` | Startmenü, Einstellungen im Spiel (F10) und `settings.ini` |
| `src/canvas.*` | Zeichenfläche der Menüs: Bilder, Schrift und Formen in Fensterauflösung |
| `src/filedialog.*` | Dateidialog für das Spiel (Windows-Standarddialog, kdialog/zenity, osascript) |
| `src/filter.*` | Bildfilter `xbr` und `crt` (CPU, mehrere Threads) |
| `src/spots.*` | klickbare Stellen hervorheben (F12) |
| `src/hires.*` | verkleinerte Figuren in Fensterauflösung |
| `src/midi.*` | Musikausgabe: MIDI-Bytestrom des MPU-401, zeitgenaue Wiedergabe der AdLib-Register |
| `src/opl.*` | FM-Synthesizer YM3812 (OPL2, AdLib), eigene Umsetzung |
| `src/sf2.*` | SoundFont-2-Synthesizer für die General-MIDI-Musik, eigene Umsetzung |
| `src/native/native.*` | Rahmen für native Funktionen: Hooks, Argumente, Aufrufe ins Original, Verifier |
| `src/native/*.cpp` | portierte Funktionen, nach Bereichen (System-Unit, Grafik, Animation, Ressourcen) |
| `docs/functions.tsv` | alle 810 Funktionen von HW.EXE (Adresse, Name, Größe) |
| `tests/regress.sh` | Vergleich Original gegen nativen Code (Verifier und Bildschirmfotos) |
| `tests/badsave/badsave.sh` | Beschädigte Spielstände werden abgelehnt und lassen sich überschreiben |

## Bekannte Einschränkungen

* Die MT-32-Fassung der Musik ist nicht angeschlossen. Die General-MIDI-Fassung braucht einen
  SoundFont; der Synthesizer kennt keinen Chorus und keine frei definierten Modulatoren der
  SoundFont-Datei (nur die Standard-Modulatoren).
* Die Sound-Blaster-Effekte werden vom Spiel per DMA geschickt und mit 44,1 kHz ausgegeben
  (einfache Umrechnung der Abtastrate, wie bei einer echten Karte ohne Filter).

## Hilfen zur Fehlersuche

Diese Umgebungsvariablen sind für automatische Tests gedacht: Mit `HWSAGA_SCRIPT`, `HWSAGA_SHOTS` oder
`HWSAGA_DETERMINISTIC` erscheint kein Startmenü und `settings.ini` wird nicht gelesen, damit
Testläufe immer gleich ablaufen.

| Variable | Wirkung |
|---|---|
| `HWSAGA_SHOTS=DIR` | Verzeichnis für Bildschirmfotos (BMP) |
| `HWSAGA_SHOT_MS=N` | alle N ms ein Bildschirmfoto |
| `HWSAGA_SCRIPT=FILE` | Eingabeskript, Zeilen wie `<ms> click X Y [0/1]`, `<ms> move X Y`, `<ms> key SCANCODE`, `<ms> shot NAME`, `<ms> down/up X Y [0/1]`, `<ms> poke SEG OFF WERT`, `<ms> peek SEG OFF ANZAHL` (Bytes nach stderr, Datensegment ist 26), `<ms> action VERB OBJ1 [OBJ2]` (Aktion direkt auslösen, ohne Verb-Menü), `<ms> quit` |
| `HWSAGA_MUSIC=N` | Musikart für das Spiel wie in `HW.CFG`: 0 keine, 1 AdLib, 2 General MIDI, 3 MT-32, 4 CD |
| `HWSAGA_MIDI_DUMP=FILE` | alle MIDI-Bytes, die das Spiel an den MPU-401 schickt, in diese Datei |
| `HWSAGA_BREAK=21:0D77,…` | Prozessorzustand an diesen Stellen ausgeben (NE-Segment:Offset) |
| `HWSAGA_FILTER_STATS=1` | Rechenzeit des Bildfilters (ms pro Bild) nach stderr |
| `HWSAGA_FILTER_THREADS=N` | Bildfilter mit N Threads (Standard: einer pro Kern, höchstens 8) |
| `HWSAGA_SHOT_FILTERED=1` | Bildschirmfotos nach dem Bildfilter statt in 640×480 |
| `HWSAGA_PROFILE=1` | am Ende die meistbenutzten Codestellen ausgeben |
| `HWSAGA_MENU="down enter shot:a.bmp"` | das Startmenü bedienen, danach beenden: `up`, `down`, `left`, `right`, `enter`, `esc`, `q`, `e`, `mouse:X,Y`, `click`, `rclick`, `drop:DATEI`, `shot:DATEI` |
| `HWSAGA_MENU_SIZE=BxH` | Fenstergröße des Startmenüs |
| `--trace` | Dateizugriffe, CD- und Sound-Blaster-Befehle protokollieren |
| `HWSAGA_NATIVE`, `HWSAGA_VERIFY`, `HWSAGA_DETERMINISTIC` | native Funktionen schalten und prüfen, siehe [PORTING.md](PORTING.md) |

Mit `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy` läuft das Programm ohne Fenster.
