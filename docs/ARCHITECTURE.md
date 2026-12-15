# UNED // Technische Architektur & Roadmap

## Leitprinzipien des Codes
1. **Hardware-Agnostik:** Reines C++17 (ISO/IEC 14882:2017). Keine proprietären SDKs, keine GPU-Bindung, keine Plattform-Hacks.
2. **Zero-Dependency Core:** Keine externen Bibliotheken im Rechenkern. Jeder kann das Repository klonen und mit einem Standard-Compiler bauen.
3. **Saubere Schichttrennung:**
   - `zero_state.hpp`: Speichert ausschließlich das Zustandsfeld (SoA-Layout).
   - `coupling.hpp`: Verwaltet beliebige, symmetrische Verbindungsgraphen ($O(N + |E|)$) mit garantierter Symmetrie $K_{ij} = K_{ji}$.
   - `dynamics.hpp`: Operiert über Zustand und Kopplung mittels symplektischer Integration (Velocity Verlet).
   - `plasticity.hpp`: Erweitert die Dynamik um rein lokale Gewichtsadaption, homöostatische Rückführung und Emergenz-Metriken.
   - `decentralized.hpp`: Modelliert dezentrale Phasensynchronisation, flexible Kapazitätsbeiträge und deterministische Zustands-Fingerabdrücke.
   - `spacetime_metric.hpp`: Leitet Metrik, Geodäten, Kausalitätskegel und dynamische Geometrie direkt aus der Kopplungsstruktur ab.
   - `nonlinear_solitons.hpp`: Erweitert das Feld um symmetrische Nichtlinearität (Sine-Gordon) für lokalisierte Teilchen, topologische Ladung und diskrete Eigenmoden.
   - `observer_field.hpp`: Definiert Shannon-Entropie, Umwelt-Beobachter-Partitionen, Vorhersagefehler-Minimierung (Active Resonance) und strukturelles Gedächtnis.
4. **Verifikation vor Behauptung:** Jede neue theoretische Ebene wird erst aufgenommen, wenn ihre Invarianten durch automatisierte Tests bewiesen sind.

---

## Stufenplan (Evolution zur vereinheitlichten Theorie)

- **[x] Stufe 00 — Zustand 0 (`zero_state.hpp`):** Aktives Gleichgewicht, variable Dimension $N$, Determinismus, Invarianten-Prüfung.
- **[x] Stufe 01 — Impuls, Polarität & Resonanz (`coupling.hpp`, `dynamics.hpp`):** Symmetrische Auslenkung, beliebige Graphen-Kopplung, Velocity-Verlet-Integration, Energieerhaltung & Zeitumkehr.
- **[x] Stufe 02 — Adaptation, lokale Plastizität & Emergenz (`plasticity.hpp`):** Lokale Resonanz-Plastizität ($K_{ij}(t)$), homöostatische Stabilisierung, Musterdifferenzierung ohne globale Steuerung.
- **[x] Stufe 03 — Dezentrale Kopplung, Koordination & Gleichgewicht (`decentralized.hpp`):** Lokale Phasensynchronisation, flexible Knotenkapazitäten, deterministische Zustands-Integrität, Null-Zentralisierung.
- **[x] Stufe 04 — Raumzeit, Kausalität & emergente Geometrie (`spacetime_metric.hpp`):** Emergente Distanz aus Kopplung, Kausalitätskegel, endliche Ausbreitungsgeschwindigkeit und dynamische Krümmung.
- **[x] Stufe 05 — Materie, Teilchen & Quantisierung (`nonlinear_solitons.hpp`):** Nichtlineare Wellengleichungen, stabile lokalisierte Solitonen, ganzzahlige topologische Ladung, relativistische Energie-Skalierung und diskrete Moden-Quantisierung.
- **[x] Stufe 06 — Information, Beobachter & Kognition (`observer_field.hpp`):** Shannon-Entropie, Umwelt-Beobachter-Kopplung, Minimierung von Vorhersagefehlern und strukturelles Gedächtnis.
- **[ ] Stufe 07 — Korrespondenz & Falsifizierbarkeit (geplant):** Grenzfall-Benchmarks gegen klassische physikalische Gleichungen.
