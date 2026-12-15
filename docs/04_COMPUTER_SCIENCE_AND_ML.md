# 04 // Informatik, Hardware, Machine Learning & Netzwerke: Zustand 0

## 1. Hardware & Systemarchitektur
- **Zero-Initialized State:** Speicher und Register starten deterministisch bei `0` ohne Undefined Behavior.
- **Structure of Arrays (SoA):** Zustände (`x`), Impulse (`v`) und Eigenfrequenzen (`omega`) liegen in getrennten, zusammenhängenden Speicherblöcken für optimale Cache-Lokalität und automatische CPU-Vektorisierung (SIMD) auf beliebiger Hardware.

## 2. Software-Engineering
- **Zero-Dependency Core:** Reines C++17 ohne externe Abhängigkeiten.
- **Deterministischer Reset:** `reset_to_zero()` garantiert bit-identische Ausgangszustände über alle Plattformen hinweg.

## 3. Machine Learning & Künstliche Intelligenz
- **Zero-Bias Initialization:** Gewichte und Kopplungen starten ohne systematische Verzerrung ($\mathbb{E}[W] = 0$, Bias $\mathbf{b} = \mathbf{0}$).
- **Maximale Entropie:** Das Modell bleibt initial maximal aufnahmefähig.
- **Lernen als Gleichgewichtsprozess:** Optimierung minimiert den Fehler (Loss) gegen `0`.

## 4. Verteilte Systeme & Netzwerktechnik
- **Zero-Centralization:** Kein Single Point of Failure; symmetrische Peer-to-Peer-Topologie; lokale Souveränität und kryptografische Verifikation statt zentraler Kontrolle.
