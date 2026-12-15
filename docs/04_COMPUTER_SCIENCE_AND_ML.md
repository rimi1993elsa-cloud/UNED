# 04 // Informatik, Hardware, Machine Learning & Netzwerke: Zustand 0

## 1. Hardware & Systemarchitektur
Auf Maschinenebene ist ein sauber definierter Startzustand die Grundlage jeder Verlässlichkeit:
- **Zero-Initialized State:** Speicherbereiche und Register starten nicht mit zufälligen Restdaten (Undefined Behavior), sondern deterministisch bei `0`.
- **Cache-Effizienz (Structure of Arrays, SoA):** Statt Daten pro Objekt zu verschachteln, liegen Zustände (`x`), Impulse (`v`) und Parameter (`omega`) in getrennten, zusammenhängenden Speicherblöcken. Das maximiert die Cache-Lokalität auf jeder Standard-CPU und ermöglicht automatische Vektorisierung (SIMD) ohne proprietäre Hardware-Bindung.

## 2. Software-Engineering
- **Zero-Dependency Core:** Der Rechenkern besteht aus reinem, standardkonformem C++17. Keine externen Frameworks, kein versteckter Laufzeit-Overhead, maximale Portabilität über Betriebssysteme und Prozessorarchitekturen hinweg.
- **Deterministischer Reset:** Eine Operation `reset_to_zero()` garantiert, dass das System jederzeit verlustfrei und bit-identisch in den Ausgangszustand zurückkehren kann.

## 3. Machine Learning & Künstliche Intelligenz
Im modernen Machine Learning entscheidet der Ausgangszustand maßgeblich über Qualität, Fairness und Konvergenz:
- **Zero-Bias Initialization:** Gewichts- und Kopplungsmatrizen starten ohne systematische Verzerrung ($\mathbb{E}[W] = 0$, Bias $\mathbf{b} = \mathbf{0}$).
- **Maximale Entropie (Zero-Prior):** Das System presst Eingaben nicht von Beginn an in starre, vorgefertigte Muster, sondern bleibt maximal aufnahmefähig.
- **Lernen als Gleichgewichtsprozess:** Training (Optimierung) bedeutet mathematisch, den Vorhersage- oder Energiefehler (Loss $L$) schrittweise gegen `0` zu minimieren, bis das Modell in einen stabilen, generalisierbaren Zustand konvergiert.

## 4. Verteilte Systeme & Netzwerktechnik
Übertragen auf Netzwerke steht Zustand `0` für **Zero-Centralization**:
- **Single Point of Failure = 0:** Kein zentraler Server, dessen Ausfall oder Zensur das Gesamtsystem lahmlegt.
- **Symmetrische Peer-to-Peer-Topologie:** Alle Knoten starten mit identischen Rechten und Protokollen.
- **Lokale Souveränität & Zero-Trust:** Daten und Berechnungen bleiben primär lokal beim Nutzer; Vertrauen entsteht durch kryptografische und mathematische Verifikation, nicht durch zentrale Instanzen.
