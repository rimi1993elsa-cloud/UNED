# UNED // Technische Architektur & Roadmap

## Leitprinzipien des Codes
1. **Hardware-Agnostik:** Reines C++17 (ISO/IEC 14882:2017). Keine proprietären SDKs, keine GPU-Bindung, keine Plattform-Hacks.
2. **Zero-Dependency Core:** Keine externen Bibliotheken im Rechenkern. Jeder kann das Repository klonen und mit einem Standard-Compiler bauen.
3. **Saubere Schichttrennung:**
   - `zero_state.hpp`: Speichert ausschließlich das Zustandsfeld (SoA-Layout).
   - `coupling.hpp`: Verwaltet beliebige, symmetrische Verbindungsgraphen ($O(N + |E|)$) mit garantierter Symmetrie $K_{ij} = K_{ji}$.
   - `dynamics.hpp`: Operiert über Zustand und Kopplung mittels symplektischer Integration (Velocity Verlet).
   - `plasticity.hpp`: Erweitert die Dynamik um rein lokale Gewichtsadaption, homöostatische Rückführung und Emergenz-Metriken.
   - `decentralized.hpp`: Modelliert dezentrale Phasensynchronisation, flexible Kapazitätsbeiträge, deterministische Zustands-Fingerabdrücke und Gleichgewichtsprüfung ohne zentrale Instanz.
4. **Verifikation vor Behauptung:** Jede neue theoretische Ebene wird erst aufgenommen, wenn ihre Invarianten durch automatisierte Tests bewiesen sind.

---

## Stufenplan (Evolution des Fundaments)

- **[x] Stufe 00 — Zustand 0 (`zero_state.hpp`):** Aktives Gleichgewicht, variable Dimension $N$, Determinismus, Invarianten-Prüfung.
- **[x] Stufe 01 — Impuls, Polarität & Resonanz (`coupling.hpp`, `dynamics.hpp`):** Symmetrische Auslenkung, beliebige Graphen-Kopplung, Velocity-Verlet-Integration, Energieerhaltung & Zeitumkehr.
- **[x] Stufe 02 — Adaptation, lokale Plastizität & Emergenz (`plasticity.hpp`):** Lokale Resonanz-Plastizität ($K_{ij}(t)$), homöostatische Stabilisierung, Musterdifferenzierung ohne globale Steuerung.
- **[x] Stufe 03 — Dezentrale Kopplung, Koordination & Gleichgewicht (`decentralized.hpp`):** Lokale Phasensynchronisation (Kuramoto-Dynamik), flexible Knotenkapazitäten, deterministische Zustands-Integrität, Null-Zentralisierung.
