# UNED — Das offene Fundament (Stufen 00 bis 04)

> **„0 ist nicht die Abwesenheit von allem, sondern das aktive Gleichgewicht von allem. Aus dieser Balance entstehen Bewegung, Resonanz, Selbstorganisation, dezentrale Koordination und emergente Raumzeit.“**

**UNED** ist eine offene, interdisziplinäre Grundlage, die Philosophie, Mathematik, Naturwissenschaften, Informatik, Machine Learning und dezentrale Systemarchitektur auf einem einzigen, durchgehenden Prinzip vereint.

Das Projekt ist so aufgebaut, dass **jeder Mensch** die Grundidee ohne Vorwissen erfassen kann – und gleichzeitig jeder Wissenschaftler oder Entwickler jede einzelne Aussage mathematisch und mit ausführbarem, plattformunabhängigem Code überprüfen kann.

---

## Die Architektur im Überblick

### Stufe 00 — Zustand 0 (Aktives Gleichgewicht)
Der neutrale, deterministische und vorurteilsfreie Ausgangspunkt für beliebige Dimensionen $N$ und beliebige Skalen.
- **Prinzip:** Symmetrie, Null-Drift, Energie-Grundniveau, Zero-Bias, Zero-Dependency, Null-Monopol.
- **Code:** `include/uned/zero_state.hpp`

### Stufe 01 — Impuls, Polarität & Resonanz (Dynamik & Kopplung)
Wie aus dem Zustand `0` Bewegung, Wellen, Information und Bindung entstehen – ohne das Gesamtgleichgewicht oder die Energieerhaltung jemals zu verletzen.
- **Prinzip:** Symmetrische Auslenkung (`+` und `-` im Paar), flexible Nachbarschafts-Kopplung, zeitumkehrbare symplektische Integration (Velocity Verlet), lokale Informationsausbreitung.
- **Code:** `include/uned/coupling.hpp`, `include/uned/dynamics.hpp`

### Stufe 02 — Adaptation, lokale Plastizität & Emergenz (Selbstorganisation)
Wie ein Netzwerk seine eigenen Verbindungen rein lokal an wiederkehrende Muster anpasst, stabile Strukturen bildet und sich durch Homöostase selbst im Gleichgewicht hält – ohne zentrale Steuerung und ohne globales Backpropagation.
- **Prinzip:** Lokale Resonanz-Plastizität (was gemeinsam schwingt, stärkt seine Bindung), homöostatische Rückführung, strikte Symmetrie- und Balance-Erhaltung während der Umstrukturierung.
- **Code:** `include/uned/plasticity.hpp`

### Stufe 03 — Dezentrale Kopplung, Koordination & Gleichgewicht (Netzwerk & Gesellschaft)
Wie eigenständige Knoten ohne zentralen Dirigenten, ohne Single Point of Failure und ohne starre Zwangsquoten über lokale Nachbarschafts-Kopplung, faire Kapazitätsbeiträge und verifizierbaren Konsens zusammenwirken.
- **Prinzip:** Dezentrale Synchronisation (Phasenkopplung auf beliebigen Graphen), flexible Kapazitäts- und Ressourcenbeiträge, deterministische Zustands-Fingerabdrücke und Konvergenz ohne Zwangshierarchie.
- **Code:** `include/uned/decentralized.hpp`

### Stufe 04 — Raumzeit, Kausalität & emergente Geometrie
Wie *Abstand*, *Raum*, *Kausalitätskegel* und eine *endliche Ausbreitungsgeschwindigkeit* rein aus der Kopplungsstruktur entstehen – ohne einen vorher existierenden, leeren Hintergrundraum vorauszusetzen.
- **Prinzip:** Emergente geodätische Distanz aus lokalen Kopplungen ($d_{\text{eff}} = 1/\sqrt{K_{ij}}$), Kausalitätshorizonte durch lokale Signalausbreitung, Wechselwirkung zwischen Bindungsdichte und Raumgeometrie.
- **Code:** `include/uned/spacetime_metric.hpp`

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
| `docs/06_ADAPTATION_AND_EMERGENCE.md` | Gesamtausarbeitung Stufe 02 (Plastizität & Emergenz) | Alle & Fachdisziplinen |
| `docs/07_DECENTRALIZED_EQUILIBRIUM.md` | Gesamtausarbeitung Stufe 03 (Dezentrales Protokoll & Koordination) | Alle & Fachdisziplinen |
| `docs/08_SPACETIME_AND_CAUSALITY.md` | Gesamtausarbeitung Stufe 04 (Raumzeit, Kausalität & Geometrie) | Alle & Fachdisziplinen |
| `docs/ARCHITECTURE.md` | Technischer Aufbau & Erweiterungs-Roadmap | Entwickler & Architekten |
| `include/uned/zero_state.hpp` | C++17 Core: Dynamisches Zustandsfeld (Zustand 0) | Entwickler |
| `include/uned/coupling.hpp` | C++17 Core: Flexible, symmetrische Kopplungstopologie | Entwickler |
| `include/uned/dynamics.hpp` | C++17 Core: Symplektischer Integrator & Resonanz-Engine | Entwickler |
| `include/uned/plasticity.hpp` | C++17 Core: Lokale Plastizität, Homöostase & Emergenz | Entwickler |
| `include/uned/decentralized.hpp` | C++17 Core: Dezentrale Synchronisation, Kapazität & Integrität | Entwickler |
| `include/uned/spacetime_metric.hpp` | C++17 Core: Emergente Metrik, Geodäten & Kausalitätskegel | Entwickler |
| `tests/test_zero_foundation.cpp` | Verifikation der Invarianten von Stufe 00 | Qualitätssicherung |
| `tests/test_dynamics_resonance.cpp` | Verifikation von Energieerhaltung, Balance & Zeitumkehr | Qualitätssicherung |
| `tests/test_adaptation_emergence.cpp` | Verifikation von Plastizität, Musterbildung & Homöostase | Qualitätssicherung |
| `tests/test_decentralized_equilibrium.cpp` | Verifikation von dezentraler Synchronisation & Integrität | Qualitätssicherung |
| `tests/test_spacetime_causality.cpp` | Verifikation von Metrik-Axiomen, Kausalitätskegel & Krümmung | Qualitätssicherung |
| `examples/wave_resonance_demo.cpp` | Live-Demo Stufe 01: Welle aus Zustand 0 im Terminal | Alle |
| `examples/adaptation_emergence_demo.cpp` | Live-Demo Stufe 02: Selbstorganisation im Terminal | Alle |
| `examples/decentralized_mesh_demo.cpp` | Live-Demo Stufe 03: Dezentrales Netzwerk ohne Zentrale | Alle |
| `examples/spacetime_causality_demo.cpp` | Live-Demo Stufe 04: Kausalitätskegel & emergente Krümmung | Alle |

---

## Schnellstart (Kompilieren & Verifizieren)

Reines, standardkonformes **C++17** ohne externe Bibliotheken und ohne Bindung an spezielle Hardware. Läuft auf Linux, macOS und Windows.

### Mit CMake
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/wave_resonance_demo
./build/adaptation_emergence_demo
./build/decentralized_mesh_demo
./build/spacetime_causality_demo
```

### Direkt mit g++ oder clang++
```bash
# Alle Tests ausfuehren
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_zero_foundation.cpp -o test_zero
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_dynamics_resonance.cpp -o test_dynamics
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_adaptation_emergence.cpp -o test_adaptation
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_decentralized_equilibrium.cpp -o test_decentralized
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude tests/test_spacetime_causality.cpp -o test_spacetime
./test_zero && ./test_dynamics && ./test_adaptation && ./test_decentralized && ./test_spacetime

# Demos starten
g++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Iinclude examples/spacetime_causality_demo.cpp -o spacetime_demo
./spacetime_demo
```
