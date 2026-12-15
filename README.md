# UNED — Das offene Fundament (00 & 01)

> **„0 ist nicht die Abwesenheit von allem, sondern das aktive Gleichgewicht von allem. Jede Bewegung ist eine vorübergehende, symmetrische Auslenkung aus dieser Balance.“**

**UNED** ist eine offene, interdisziplinäre Grundlage, die Philosophie, Mathematik, Naturwissenschaften, Informatik, Machine Learning und dezentrale Systemarchitektur auf einem einzigen, durchgehenden Prinzip vereint.

Das Projekt ist so aufgebaut, dass **jeder Mensch** die Grundidee ohne Vorwissen erfassen kann – und gleichzeitig jeder Wissenschaftler oder Entwickler jede einzelne Aussage mathematisch und mit ausführbarem, plattformunabhängigem Code überprüfen kann.

---

## Die Architektur im Überblick

### Stufe 00 — Zustand 0 (Aktives Gleichgewicht)
Der neutrale, deterministische und vorurteilsfreie Ausgangspunkt für beliebige Dimensionen $N$ und beliebige Skalen.
- **Prinzip:** Symmetrie, Null-Drift, Energie-Grundniveau, Zero-Bias, Zero-Dependency, Null-Monopol.
- **Code:** `include/uned/zero_state.hpp`

### Stufe 01 — Impuls, Polarität & Resonanz (Dynamik & Kopplung)
Wie aus dem Zustand `0` Bewegung, Wellen, Information, Bindung und dezentrale Kommunikation entstehen – ohne das Gesamtgleichgewicht oder die Energieerhaltung jemals zu verletzen.
- **Prinzip:** Symmetrische Auslenkung (`+` und `-` im Paar), flexible Nachbarschafts-Kopplung, zeitumkehrbare symplektische Integration (Velocity Verlet), lokale Peer-to-Peer-Informationsausbreitung.
- **Code:** `include/uned/coupling.hpp`, `include/uned/dynamics.hpp`

---

## Struktur des Repositories

| Pfad | Inhalt | Zielgruppe |
| :--- | :--- | :--- |
| `docs/00_ZERO_FOUNDATION_COMPLETE.md` | Gesamtausarbeitung Stufe 00 (Zustand 0) | Alle (Einstieg) |
| `docs/01_PHILOSOPHY_AND_SOCIETY.md` | Ontologie, Ethik, Gesellschaft & Ökonomie | Geistes- & Sozialwissenschaften |
| `docs/02_MATHEMATICS_AND_LOGIC.md` | Zustandsräume, Invarianten & Toleranzen | Mathematik & Logik |
| `docs/03_NATURAL_SCIENCES.md` | Physik, Quantenmechanik, Chemie & Biologie | Naturwissenschaften |
| `docs/04_COMPUTER_SCIENCE_AND_ML.md` | Hardware, Software, ML/KI & Netzwerke | IT & KI-Forschung |
| `docs/05_DYNAMICS_AND_RESONANCE.md` | Gesamtausarbeitung Stufe 01 (Impuls, Kopplung, Resonanz) | Alle & Fachdisziplinen |
| `docs/ARCHITECTURE.md` | Technischer Aufbau & Erweiterungs-Roadmap | Entwickler & Architekten |
| `include/uned/zero_state.hpp` | C++17 Core: Dynamisches Zustandsfeld (Zustand 0) | Entwickler |
| `include/uned/coupling.hpp` | C++17 Core: Flexible, symmetrische Kopplungstopologie | Entwickler |
| `include/uned/dynamics.hpp` | C++17 Core: Symplektischer Integrator & Resonanz-Engine | Entwickler |
| `tests/test_zero_foundation.cpp` | Verifikation der Invarianten von Stufe 00 | Qualitätssicherung |
| `tests/test_dynamics_resonance.cpp` | Verifikation von Energieerhaltung, Balance & Zeitumkehr | Qualitätssicherung |
| `examples/wave_resonance_demo.cpp` | Ausführbare Live-Demo: Welle aus Zustand 0 im Terminal | Alle |

---

## Schnellstart (Kompilieren & Verifizieren)

Reines, standardkonformes **C++17** ohne externe Bibliotheken und ohne Bindung an spezielle Hardware. Läuft auf Linux, macOS und Windows.

### Mit CMake
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/wave_resonance_demo
```

### Direkt mit g++ oder clang++
```bash
# Tests ausfuehren
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_zero_foundation.cpp -o test_zero
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_dynamics_resonance.cpp -o test_dynamics
./test_zero && ./test_dynamics

# Interaktive Wellen-Demo starten
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude examples/wave_resonance_demo.cpp -o wave_demo
./wave_demo
```
