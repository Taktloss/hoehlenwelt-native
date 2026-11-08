# Nativer Port: Vorgehen

Ziel: Die Höhlenwelt-Saga läuft vollständig als C++-Programm. HW.EXE und der x86-Interpreter
werden am Ende nicht mehr gebraucht. Gelesen werden dann nur noch die Datendateien
(`HW.001` … `HW.015`) von der CD des Spielers.

Der Weg dorthin führt Funktion für Funktion über die Laufzeitumgebung aus `hoehlenwelt-saga`:

1. Eine Funktion aus HW.EXE wird in C++ neu geschrieben und registriert.
2. Beim Laden bekommt ihr Einsprungpunkt einen Host-Trap. Jeder Aufruf aus dem Originalcode
   landet damit im C++-Code.
3. Die C++-Funktion arbeitet auf denselben Daten im Gastspeicher wie das Original. Noch nicht
   portierte Funktionen ruft sie über `callFar`/`callNear` auf.
4. Der Verifier lässt bei jedem Aufruf zuerst das Original auf einer Kopie des
   Maschinenzustands laufen und vergleicht danach Speicher, Videospeicher, Palette und
   Rückgaberegister.

Das Spiel bleibt in jedem Zwischenstand spielbar. Jede Funktion lässt sich einzeln ein- und
ausschalten.

Insgesamt hat HW.EXE 810 Funktionen mit rund 157 000 Befehlen (`docs/functions.tsv`).
Stand anzeigen:

    tools/progress.py            # Anteil pro Segment
    tools/progress.py --todo 5   # offene Funktionen in Segment 5

## Eine Funktion portieren

1. Die Funktion in `re/hw.asm` lesen (Disassembly mit Namen der Globals). Die
   Ghidra-Ausgabe in `re/decomp/segNN.c` ist eine Orientierungshilfe, verschluckt aber
   Registerdetails (INT-Aufrufe, Flags, Seiteneffekte auf Argumente).
2. In `src/native/<bereich>.cpp` implementieren und registrieren:

       {"LoadBackground", 5, 0x1AEC, 4, FAR, LoadBackground},
       //  Name           Seg Offset pop Flags  Funktion

   * `pop`: Operand von `retf N` / `ret N`, also die Zahl der Argument-Bytes.
   * `NEAR` für Funktionen, die mit `ret` zurückkehren.
   * `RET_AL`, `RET_AX`, `RET_DXAX`, `RET_BXCX`, `RET_FLAGS`: Was der Verifier als
     Ergebnis vergleicht.
   * `NO_VERIFY` nur für Funktionen, deren Ergebnis von Zeit oder Ein-/Ausgabe abhängt.
3. Argumente werden so adressiert wie im Original nach `push bp; mov bp,sp`:
   `c.argW(6)` entspricht `[bp+6]` einer far-Funktion. Bei near-Funktionen beginnen die
   Argumente bei `[bp+4]`.
4. Globale Variablen im Datensegment (DS = Segment 26) liest `c.g16(0xFB72)` und schreibt
   `c.s16(...)`. Namen der Adressen stehen in `re/globals.txt`. Im Code bekommen sie
   Konstanten wie `G_VESA_WRITE_WIN`.
5. Warteschleifen (Retrace, Timer) ersetzt `m.waitUntilUs()`. Dabei laufen Timer-Interrupt
   und Maus-Callback weiter.
6. Seltene Sonderfälle dürfen an das Original zurückgehen: `c.callOriginal()`.
7. Prüfen:

       tests/regress.sh build/hwsaga /pfad/zu/HW.CUE

   Das Skript spielt `tests/smoke.txt` zweimal mit virtueller Uhr ab: einmal nur mit
   Originalcode, einmal mit allen nativen Funktionen und dem Verifier. Abweichungen im
   Verifier oder auf Bildschirmfotos von ruhigen Stellen lassen den Test scheitern.
   Bildschirmfotos mitten in Animationen (`t*`) dürfen abweichen, weil nativer Code
   schneller ist und sich das Timing dadurch leicht verschiebt.

## Schalter

| Variable | Wirkung |
|---|---|
| `HWSAGA_NATIVE=none` | nur Originalcode |
| `HWSAGA_NATIVE=-Name,-Name2` | alle außer diesen |
| `HWSAGA_NATIVE=Name,Name2` | nur diese |
| `HWSAGA_VERIFY=all` bzw. `=Name,…` | gegen das Original prüfen |
| `HWSAGA_VERIFY_MAX=N` | höchstens N geprüfte Aufrufe pro Funktion (Standard 200) |
| `HWSAGA_DETERMINISTIC=1` | virtuelle Uhr: gleiche Eingabe ergibt gleiche Bilder; läuft schneller als Echtzeit |
| `HWSAGA_NATIVE_STATUS=1` | Liste der registrierten Funktionen |

## Reihenfolge

Portiert wird von unten nach oben. Was viele Aufrufer hat oder viel Rechenzeit braucht,
kommt zuerst.

1. **Laufzeit und Grafik-Grundfunktionen** (Segmente 25, 5, 24, 4, 20). Dazu gehören
   Pascal-RTL, Bankumschaltung, Paletten, Hintergründe, Masken, Sprites, Blitter,
   Delta-Animationen und Textausgabe.
2. **Ton und CD** (Segment 23): MIDI, Samples, MSCDEX. Danach braucht der native Code die
   Sound-Blaster- und MSCDEX-Nachbildung nicht mehr und spricht direkt mit dem Mixer.
3. **Engine** (Segmente 4, 21, 22, 24): Raumschleife, Eingabe, Verb-Menü, Wegfindung,
   Objekte, Inventar, Dialoge, Laden und Speichern.
4. **Raumskripte** (Segmente 1–3, 6–18): Setup- und Aktionsfunktionen der 62 Räume.
5. **Hauptprogramm** (`Main` 1:03C0) und Initialisierung. Danach ruft das Programm keinen
   Originalcode mehr auf. Interpreter, NE-Lader und die DOS/DPMI-Nachbildung können
   entfallen. Konstanten aus dem Datensegment (Tabellen, Texte) werden dann aus der
   HW.EXE des Spielers gelesen oder als Datendatei vorausgesetzt.

## Stand

| Bereich | Funktionen |
|---|---|
| System-Unit (25) | Move, LongMul, LongDivMod, LongShr/Shl, StrLoad, StrStore, Copy, StrConcat, Pos, StrCmp, CharToStr, Random |
| CRT (20) | Delay |
| Speicher (9) | MemMove |
| Grafik (5) | VesaSetBank, WaitVSync, SetDacPalette, LoadBackground, FadeIn, FadeOut, CursorHide |
| Animation (4) | AnimDecodeFrame (4:2C36) |
| Objekte (22, 24) | ObjectSetPos, ObjectInit, DefineHotspot, DefineGlobalHotspots (Menü, 12 Inventarplätze, Pfeile), SpriteSetFree, DrawObjectToBackground |
| Bildaufbau (24) | RenderFrame, BuildDrawList, DrawObjects, DrawObject, DrawObjectScaled (Held mit Perspektive), DrawObjectInset, RestoreBackgrounds/RestoreObjectBackground, PresentObjects/PresentObjectRect |
| Text (4, 22, 24) | RenderText, RenderTextLine, Say, ShowSayText, RemoveSayText, MarkSayText, DrawStatusLine, DrawHotspotName, UpdateStatusLine |
| Engine (22) | AnimateObjects, HeroWalkUpdate, HeroStep, StepTowards, HeroScaleByY, HeroLoadScale, EndFrame, HotspotAtCursor, HideHotspotName, ClearStatusLine |
| Wegfindung (22) | WalkTo, LineOfSight, BuildWaypointGraph, LinkStartEnd, FindPath, PathSearch (rekursive Tiefensuche, Inline-Assembler) |
| Eingabe (4, 22) | HandleInput, InventoryRefresh (22:0508, in functions.tsv „HotspotsEnable“), VerbIconClass |
| Cursor (22) | SetDirectionCursor (22:7546, in functions.tsv „ScrollInventory“), OverviewCursor (22:7769) |
| Aktionen (22) | HeroUseAnim, SetHotspotState, DefaultResponse (22:4773, Standardantwort je Verb und Art des Ziels; mit derive_room erzeugt) |
| Raum-Setups (3) | OverviewSetupA (3:0458), OverviewSetupB (3:23E8); RoomLoop (4:1F4A) nur als Prüfgrenze |
| Raumskripte (2, 12, 13) | DispatchRoomAction (2:34B2, Verteiler nach Raum), GlobalItemActions (13:34B0, Untersuchen von Gegenständen u. a.), Room1Action (12:30FE, Raumschiff), Room2Action (12:28F1), Room3Action (13:0730), Room4Action (12:258B, Höhle mit Mondauto), Room6Action (12:1EF4), Room7Action (12:1938), Room8Action (11:3B04), Room09Action … Room3EAction (alle Räume mit eigenem Skript außer 0x12 und 0x2E, die sich per Sprung nicht betreten lassen, und den vier unten genannten), CaveOverviewAction (13:1A32, Höhlenübersicht Raum 5) |

Noch Original im Bildaufbau: Objekte am Bildrand (24:06A0, 24:00E4, 24:23C0, 24:0F8F),
Zeichenmodus 3 (Farbumsetzung, 24:1451/1F35/5438/552F) und die Statuszeile (24:369A).

Raumskripte erzeugt `tools/derive_room.py SEG:OFF Name` als C++ (switch über Verb und
Aktion, if über Story-Flags). Unbekannte Befehle brechen mit Adresse ab, statt falsch
übersetzt zu werden. Derzeit kommt das Werkzeug mit 63 der 67 Raumskripte durch; es fehlen 9:2018 (Objektfelder,
`imul … 0x377`), 7:1E1C (Bildzähler als Zufall) sowie 7:0128 und 9:14E9 (`push ds`). Die Räume mit
mehreren Skripten je nach Story-Flag (0A, 0F, 20, 25, 28, 3C) sind als Room0FaAction usw.
nativ; Ausnahmen: 1:3FF5 (Raum 0A mit Flag 2580, per Sprung nicht erreichbar) und 9:14E9.
Bereichsabfragen (`case Flag of 0..1: … 2..3: …`) verfolgt es mit dem Wertebereich jedes
Flags auf dem Pfad, so dass schon entschiedene Vergleiche keinen Zweig erzeugen. Geprüft
wurden die Skripte zusätzlich mit je einem Lauf pro Raum (Sprung hinein, Verben 1, 3, 4, 5,
7 und 0xC auf alle Hotspots; rund 1250 Aufrufe ohne Abweichung). Im Regressionstest laufen die
Raumskripte unter dem nativen DispatchRoomAction und werden dort nicht verschachtelt geprüft;
die Prüfung geschieht in diesen Einzelläufen (`HWSAGA_NATIVE=-DispatchRoomAction`).
Eingeschaltet werden nur die Skripte, die ein Szenario gegen das Original prüft.

`tools/derive_setup.py` ist das Gegenstück für lange, gerade Skripte mit Flag-Abfragen
(Raum-Setup): Statt jeden Pfad bis zum Ende zu verfolgen, bestimmt es für jeden bedingten
Sprung den Punkt, an dem beide Seiten wieder zusammenlaufen (unmittelbarer Postdominator),
und gibt `if … else …` mit gemeinsamer Fortsetzung aus. Damit erzeugt sind die Setups der
Höhlenübersicht, OverviewSetupA (3:0458, Positionen bis 0x0F) und OverviewSetupB (3:23E8).

Raum-Setups enden mit `RoomLoop` (4:1F4A), der den Raum bis zum Verlassen laufen lässt und
auf Eingaben wartet. Damit der Verifier sie trotzdem prüfen kann, ist `RoomLoop` als
Durchreiche mit dem Flag `BOUNDARY` registriert: Erreicht eine geprüfte Funktion sie, wird
der Lauf (Original wie nativ) dort abgebrochen und der Zustand an dieser Stelle verglichen,
samt den Argumenten von `RoomLoop`. Danach läuft die native Fassung richtig weiter. Der
Bericht zeigt das als „up to boundary N“. `tests/overview.txt` springt an alle 40 Positionen
der Höhlenübersicht.

Lange Vergleichsketten (Raumskripte, OverviewCursor) werden nicht von Hand abgeschrieben.
Ein kleines Skript führt den Kontrollfluss des Originals für jede Kombination der Eingaben
(Position, Verb, Hotspot) aus und zeichnet die Wirkungen auf. Daraus entstehen eine
Tabelle und eine Handvoll Sonderfälle. Das Szenario prüft dann einige Einträge gegen das
Original, die Ableitung selbst ist mechanisch.

Fertig portiert, aber noch nicht eingeschaltet sind die Funktionen in `docs/pending/`
(SetCursorItem, PlaceObject, PlaceAnim). Keines der Testszenarien ruft sie auf. Sie werden
registriert, sobald ein Szenario sie gegen das Original prüfen kann.

6-Byte-Reals (Turbo-Pascal `Real`) rechnet vorerst die Original-Laufzeit: `src/native/real.h`
übergibt sie in Registern (`AX:BX:DX`, zweiter Operand `CX:SI:DI`).

Der Verifier schaltet beim Vergleichslauf alle nativen Funktionen ab. Eine Prüfung von
`RenderFrame` vergleicht also den kompletten Bildaufbau mit reinem Originalcode. Zum
Maschinenzustand gehören auch Deskriptortabelle und Speicherverwaltung der DPMI-Nachbildung.
Originale, die auf Eingaben warten (Verb-Menü, Spielmenü), kehren mit angehaltenen
Interrupts nie zurück. Nach 150 Mio. Befehlen bricht der Verifier sie ab, stellt den Zustand
wieder her und lässt nur die native Fassung laufen. Im Bericht erscheint das als „interactive“.
Funktionen, die nur verschachtelt aufgerufen werden, prüft man einzeln, indem man den
Aufrufer abschaltet, z. B. `HWSAGA_NATIVE=-AnimateObjects HWSAGA_VERIFY=SYS_Random`.

Testszenarien: `tests/smoke.txt` (Intro, Raumwechsel), `tests/ui.txt` (Inventar, Laufen,
Objektnamen, Menü), `tests/talk.txt` (Verb-Menü, „Untersuche Konsolen“, Sprechtext), `tests/inv.txt`
(Inventarleiste, Blättern, Verb-Menü auf einem Gegenstand), `tests/walk.txt` (Laufen mit
Wegfindung zu mehreren Zielen), `tests/cave.txt` (lädt den Spielstand `tests/saves/SAVE.002`
über das Spielmenü: Höhlenraum, Laufen, Ausgang zur Höhlenübersicht (Raum 5), dort zwei
Höhlen weiter und hinunter zum Buch, Buch nehmen, Atemmaske benutzen, Geldbörse und Klotz
untersuchen; das Geld wird dafür per `poke` auf 42 gesetzt),
`tests/room1.txt` (Startraum: alle Hotspots untersuchen, dann die Aktionen des Raums direkt
mit dem Skriptbefehl `action` auslösen), `tests/rooms1.txt` (springt per `poke` auf
`g_room`/`g_leaveRoom` in die Räume 2, 3, 6, 7 und 8 und untersucht dort alle Hotspots;
prüft nur über den Verifier), `tests/rooms2.txt` und `tests/rooms3.txt` (ebenso für die
Räume B–E, 10, 11, 14 und 15–1A, 9; Raum 9 zuletzt, weil er einen Dialog startet),
`tests/rooms4.txt` bis `tests/rooms6.txt` (die Räume 13–3E), `tests/rooms7.txt` und
`tests/rooms8.txt` (Räume mit Flag-Varianten: Flag per `poke` setzen, dann hineinspringen),
`tests/look.txt` (gleicher Spielstand: Felsen, Sternbilder, Mondauto, Boden untersuchen,
Tunnel links).

`regress.sh` startet alle Läufe parallel (`JOBS`, Standard: Anzahl der CPUs) und berichtet danach in der Reihenfolge der Szenarien. Es gibt jedem Lauf einen eigenen Speicherordner (`HWSAGA_SAVEDIR`) mit Kopien
von `tests/saves/`. Der Speicherordner des Spielers bleibt unberührt. Beim Klicken in
Skripten gilt: Hotspots werden mit Mausposition + 16 (Cursor-Versatz) geprüft. Im
Spielmenü ist links „Laden“ (x 88–167, y 66–103) und rechts „Speichern“. Screenshots, die mitten in eine Bewegung fallen, heißen `t*`.

Zeitabhängiger Fehler im Spiel: Solange DS:FBEA gesetzt ist, entfernt das Spiel einen
Sprechtext nur, wenn der Bildzähler DS:0316 genau DS:FB76 trifft (22:87A2). Läuft er
vorbei, bleibt das Textobjekt mit schon freigegebenem Sprite in der Zeichenliste. Der
Emulator gibt freigegebenen Selektoren ihre alte Basis (wie `selBase`), damit Original
und native Seite denselben Speicher sehen; die Bilder danach hängen trotzdem vom Timing
ab (`room1.txt` meldet sie deshalb nur).
