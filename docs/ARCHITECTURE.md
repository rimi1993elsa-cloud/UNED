# UNED // Technische Architektur & Roadmap

## Leitprinzipien des Codes
1. **Hardware-Agnostik:** Reines C++17 (ISO/IEC 14882:2017). Keine proprietären SDKs, keine GPU-Bindung, keine Plattform-Hacks.
2. **Zero-Dependency Core:** Keine externen Bibliotheken im Rechenkern. Jeder kann das Repository klonen und mit einem Standard-Compiler bauen.
3. **Trennung von Zustand, Topologie und Dynamik:**
   - `zero_state.hpp`: Speichert ausschließlich das Zustandsfeld (SoA-Layout).
   - `coupling.hpp`: Definiert beliebige, variable Verbindungsgraphen ($O(N + |E|)$).
   - `dynamics.hpp`: Operiert über Zustand und Kopplung mittels symplektischer Integration.
4. **Verifikation vor Behauptung:** Jede neue theoretische Ebene wird erst aufgenommen, wenn ihre Invarianten durch automatisierte Tests bewiesen sind.

---

## Stufenplan (Evolution des Fundaments)

- **[x] Stufe 00 — Zustand 0 (`zero_state.hpp`):** Aktives Gleichgewicht, variable Dimension $N$, Determinismus, Invarianten-Prüfung.
- **[x] Stufe 01 — Impuls, Polarität & Resonanz (`coupling.hpp`, `dynamics.hpp`):** Symmetrische Auslenkung, beliebige Graphen-Kopplung, Velocity-Verlet-Integration, Energieerhaltung & Zeitumkehr.
- **[ ] Stufe 02 — Adaptation & Emergenz (geplant):** Lokale Plastizität (dynamische Kopplungsgewichte $K_{ij}(t)$), Attraktoren, Mustererkennung und Selbstorganisation.
- **[ ] Stufe 03 — Dezentrales Protokoll (geplant):** Zustandssynchronisation über verteilte Knoten ohne zentralen Server (P2P-Resonanz).
