# Mycelia-Anticheat

Vollständiger Mini-POC, der ein kleines C++-Spiel, einen simulierten Cheat-Pfad und einen Mycelia-Adapter in einem repo vereint. Fokus liegt auf einer klaren Anti-Cheat-API und reproduzierbarem Logging für legale und manipulierte Sessions.

## Inhalt
- **Game Core** (`src/game`): Minimaler Update-Loop mit Player + 10 Gegnern, Zustände liegen in einem gemeinsamen GPU-Buffer-Abbild.
- **Cheat/Debug Tool** (`src/cheat`): Schreibt direkt in den simulierten GPU-Buffer und erhöht die HP des Spielers.
- **Mycelia Adapter** (`src/mycelia`): Baut Featurevektoren, ruft eine GPU-ähnliche Ähnlichkeitsfunktion auf und erzeugt Ereignisse.
- **Telemetry & Logging** (`src/telemetry`): Persistiert Events und Feature-Dumps getrennt nach legalen und Cheat-Runs.
- **Build/Run**: CMake-Projekt für einen einzigen ausführbaren Prototypen.

## Build & Run
```bash
cd Mycelia-Anticheat
cmake -S . -B build
cmake --build build
# Legal Session
./build/mycelia_anticheat
# Cheat Session (HP wird alle 45 Frames manipuliert)
./build/mycelia_anticheat --cheat
```

Ausgaben landen in `data/legal` bzw. `data/cheat`:
- `events/events.log`: Frame, Event-Name, Payload
- `features/features.csv`: Frame, Similarity-Wert, Threshold, Suspicious-Flag + Featurewerte

## Datenpfad
1. **Game World** erzeugt pro Frame ein `SimulationFrame` mit Player- und Gegnerzuständen. Alle Daten sind zusätzlich als Byte-View verfügbar, um GPU-Buffer-Schreibzugriffe zu simulieren.
2. **Cheat-Patcher** schreibt (optional) direkt in die Bytes des Buffers und erhöht die HP des Spielers, ohne Engine-Logik auszulösen.
3. **Feature Builder** verwandelt den Snapshot in einen kompakten Featurevektor (HP, Position, Geschwindigkeit, Gegner-Zentroid und mittlere HP).
4. **Similarity Engine** simuliert `execute_pairwise_similarity_gpu` über Kosinus-Ähnlichkeit zu Historienvektoren. Ergebnisse unterhalb des Thresholds markieren outliers.
5. **Telemetry Logger** schreibt Events und Feature-Dumps für Offline-Analyse und Verteilungsvergleich zwischen legalen und manipulierten Läufen.

## Anti-Cheat-API (POC)
- **Inputs aus dem Spiel**
  - `PlayerState` + `EnemyState` mit festen Feldern (ID, HP, Position, Velocity).
  - Frame-Index, Delta-Time, Anzahl Gegner (für Normalisierung).
- **Outputs von Mycelia**
  - `SimilarityResult` pro Frame (Score, Threshold, Suspicious-Flag).
  - Events bei Outlier-Detektion oder Heartbeats.
- **Versionierung & Kompatibilität**
  - Strikte Struct-Layouts in `include/game_types.h`.
  - Feature-Schema durch den `FeatureBuilder` fixiert; Änderungen bedürfen Schema-Bump.
  - Threshold konfigurierbar im `SimilarityEngine`.
- **Performance/Praktikabilität**
  - Feature-Historie als Ringpuffer (Standard: 120 Frames).
  - O(N) Pairwise-Kosinus als CPU-Simulation; GPU-Dispatch kann über denselben Vertrag realisiert werden.

## Analyse-Ansatz
- **Legale Sessions**: dienen als Referenz für Featureverteilungen (HP-Verlauf, Bewegung, Gegner-Zentroid).
- **Cheat-Sessions**: HP-Manipulation erzeugt Ausreißer in Ähnlichkeitsscores und Events.
- **Fragen**: Wo weichen Verteilungen ab? Welche Features haben höchste Aussagekraft? Wie stabil ist der Threshold?

## Dateien & Ordner
- `CMakeLists.txt`: Build-Konfiguration
- `include/game_types.h`: Gemeinsame Datentypen und Telemetriestrukturen
- `src/main.cpp`: Einstiegspunkt für Simulation und Logging
- `src/game/*`: Buffer-Management und Welt-Update
- `src/cheat/*`: Direkte Buffer-Manipulation
- `src/mycelia/*`: Featureaufbereitung und Ähnlichkeitsschätzung
- `src/telemetry/*`: Logging
- `data/`: Ergebnis-Ordner (wird beim Lauf befüllt)

