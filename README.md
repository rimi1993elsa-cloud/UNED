# UNED — 00 // Das Fundament: Zustand 0

> **„0 ist nicht die Abwesenheit von allem, sondern das aktive Gleichgewicht von allem.“**

**UNED** ist ein offenes, interdisziplinäres Fundament, das Philosophie, Mathematik, Naturwissenschaften, Informatik, Machine Learning und gesellschaftliche Infrastruktur auf einem einzigen, gemeinsamen Ausgangspunkt vereint: dem **Zustand 0**.

Dieses Paket bildet **Stufe 00** des Projekts. Es ist bewusst so aufgebaut, dass **jeder Mensch** – unabhängig von Vorwissen oder Fachrichtung – den Kern verstehen und gleichzeitig jeder Wissenschaftler oder Entwickler die Aussagen mathematisch und per ausführbarem Code überprüfen kann.

---

## Warum beginnen wir bei 0?

In den meisten Disziplinen wird `0` als „Nichts“, „Leere“ oder „Stillstand“ missverstanden. In Wahrheit ist `0` in der Natur, in der Mathematik und in der Informatik der **neutrale Gleichgewichtszustand**:

- **Alltag:** Eine perfekt ausbalancierte Waage zeigt `0` – nicht weil nichts auf ihr liegt, sondern weil sich alle Kräfte exakt ausgleichen.
- **Mathematik:** Der variable Ursprung jedes Zustandsraums, unabhängig von Dimension oder Zahlenbasis.
- **Physik & Chemie:** Das energetische Grundniveau und der Zustand minimaler innerer Spannung, nach dem jedes System strebt.
- **IT & Machine Learning:** Ein sauber initialisierter, deterministischer, vorurteilsfreier Zustand ohne versteckte Verzerrung (Zero-Bias, Zero-Dependency).
- **Gesellschaft & Netzwerke:** Null-Monopol, gleiche Ausgangsbedingungen und dezentrale Souveränität.

---

## Inhalt dieses Pakets

| Pfad | Inhalt | Zielgruppe |
| :--- | :--- | :--- |
| `docs/00_ZERO_FOUNDATION_COMPLETE.md` | Vollständige Gesamtausarbeitung über alle Ebenen hinweg | Alle (Einstieg & Überblick) |
| `docs/01_PHILOSOPHY_AND_SOCIETY.md` | Ontologie, Erkenntnistheorie, Ethik, Gesellschaft & Ökonomie | Philosophie, Sozial- & Geisteswissenschaften |
| `docs/02_MATHEMATICS_AND_LOGIC.md` | Formale Definitionen, variable Zustandsräume, Invarianten | Mathematik & Theoretische Informatik |
| `docs/03_NATURAL_SCIENCES.md` | Physik, Quantenmechanik, Chemie, Thermodynamik & Biologie | Naturwissenschaften |
| `docs/04_COMPUTER_SCIENCE_AND_ML.md` | Hardware, Software-Engineering, ML/KI & Verteilte Systeme | IT, Entwickler & KI-Forschung |
| `include/uned/zero_state.hpp` | Reiner, hardware-agnostischer C++17-Rechenkern (Zero-Dependency) | Entwickler & Systemarchitekten |
| `tests/test_zero_foundation.cpp` | Ausführbare Verifikation aller mathematischen Invarianten | Qualitätsprüfung & Benchmarks |

---

## Schnellstart (Verifikation ausführen)

Der Code benötigt keinerlei externe Bibliotheken und läuft auf jeder Standard-Hardware (Linux, macOS, Windows) mit einem C++17-fähigen Compiler.

### Option A: Direkt mit CMake
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/test_zero_foundation
```

### Option B: Direkt mit g++ / clang++
```bash
g++ -std=c++17 -O3 -Wall -Wextra -Iinclude tests/test_zero_foundation.cpp -o test_zero_foundation
./test_zero_foundation
```

Erwartete Ausgabe:
```text
[PASS] UNED 00_ZERO_FOUNDATION: Alle Invarianten ueber alle Dimensionen und Datentypen verifiziert.
```
