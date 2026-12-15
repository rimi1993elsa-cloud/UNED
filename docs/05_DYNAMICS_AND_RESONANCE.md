# 05 // Erweiterung 01: Impuls, Polarität, Kopplung & Resonanz

> **Kernsatz:** „Ein geschlossenes System verlässt den Zustand `0` niemals einseitig. Jede echte Bewegung entsteht als symmetrisches Paar (`+` und `-`), breitet sich über lokale Verbindungen als Welle aus und bewahrt dabei sowohl Energie als auch Gesamtbalance.“

---

## 0. Für alle verständlich: Wie entsteht Leben und Bewegung aus der 0?

Stellen Sie sich eine Reihe von Menschen vor, die sich an den Händen halten und ruhig dastehen (Zustand `0`).
Wenn eine Person einen Schritt nach vorne macht (`+`) und ihr Nachbar gleichzeitig einen Schritt nach hinten (`-`), bleibt der gemeinsame Schwerpunkt der Gruppe exakt auf `0`. Doch durch die verbundenen Hände entsteht eine Bewegung, die sich wie eine Welle durch die gesamte Reihe fortpflanzt.

Genau das ist **Stufe 01** in UNED:
1. **Symmetrischer Impuls (Polarität):** Ein Impuls erzeugt immer eine positive Auslenkung (`+`) und eine gleich große Gegenbewegung (`-`). Das Gesamtgleichgewicht bleibt `0`.
2. **Kopplung (Verbindung):** Knoten sind nicht isoliert, sondern über flexible Verbindungen verknüpft.
3. **Resonanz & Interferenz:** Wellen treffen aufeinander, verstärken sich (konstruktive Interferenz) oder heben sich lokal auf (destruktive Interferenz) – und transportieren so Information durch das gesamte System, ohne dass ein zentraler Chef den Takt vorgeben muss.

---

## 1. Interdisziplinäre Sicht: Ein Prinzip in allen Disziplinen

### Philosophie & Gesellschaft — *Polarität als Dialog*
Gegensätze (`+` und `-`) sind keine Feinde, sondern zwei Hälften derselben Bewegung. Ohne Polarität gibt es keine Entwicklung; ohne Kopplung zerfällt Polarität in Isolation. In gesellschaftlichen Systemen bedeutet das: Dezentrale Gemeinschaften koordinieren sich über direkte Nachbarschafts-Resonanz (Austausch auf Augenhöhe), nicht über zentrale Befehlsstrukturen.

### Mathematik — *Gekoppelte Differentialgleichungen & Symplektik*
Sei ein System aus $N$ Knoten gegeben, verbunden durch eine beliebige, symmetrische Kopplungsmatrix $K$ ($K_{ij} = K_{ji} \ge 0$, $K_{ii} = 0$). Die Topologie ist vollkommen variabel (Kette, Ring, Gitter, freier Graph).

1. **Bewegungsgleichung pro Knoten $i$:**
   $$\ddot{x}_i = -\omega_i^2 x_i + \sum_{j \in \mathcal{N}(i)} K_{ij} (x_j - x_i)$$
   Dabei ist $\mathcal{N}(i)$ die Menge der direkten Nachbarn von Knoten $i$.

2. **Gesamtenergie (Hamilton-Funktion):**
   $$E(\mathbf{x}, \mathbf{v}) = \underbrace{\frac{1}{2} \sum_{i=1}^{N} v_i^2}_{E_{\text{kin}}} + \underbrace{\frac{1}{2} \sum_{i=1}^{N} \omega_i^2 x_i^2}_{E_{\text{lokal}}} + \underbrace{\frac{1}{4} \sum_{i=1}^{N} \sum_{j \in \mathcal{N}(i)} K_{ij} (x_i - x_j)^2}_{E_{\text{kopplung}}}$$
   (Der Faktor $\frac{1}{4}$ vermeidet die Doppelzählung jeder symmetrischen Verbindung $(i, j)$.)

3. **Symmetrischer Impuls (Balance-Erhaltung):**
   Wird ein Impuls paarweise injiziert ($\Delta x_a = +\delta, \Delta x_b = -\delta$ oder $\Delta v_a = +\delta, \Delta v_b = -\delta$), bleibt bei einheitlicher Grundfrequenz $\omega$ die Netto-Balance $B(t) = \sum x_i(t) = 0$ zu jedem Zeitpunkt $t$ exakt erhalten.

### Physik & Quantenmechanik — *Wellen, Superposition & Zeitumkehr*
- **Superposition:** Da die Grundgleichung linear in $x$ ist, überlagern sich mehrere Wellen verlustfrei.
- **Konstruktive & Destruktive Interferenz:** Zwei gegenläufige Wellen können sich an einem Knoten kurzzeitig auf `0` auslöschen, während ihre Energie vollständig in der Geschwindigkeit $v$ (kinetische Energie) gespeichert bleibt – danach laufen sie ungestört weiter.
- **Zeitumkehrbarkeit:** Die mikroskopische Dynamik ist reversibel. Kehrt man alle Impulse um ($\mathbf{v} \to -\mathbf{v}$), läuft die Welle exakt zu ihrem Ursprung zurück.

### Chemie & Thermodynamik — *Bindungsenergie & Eigenschwingungen*
Die Kopplungsstärke $K_{ij}$ entspricht der Bindungssteifigkeit zwischen Atomen in einem Molekül oder Kristallgitter. Aus der Kopplung entstehen kollektive Eigenschwingungen (Normalmoden): Das Gesamtsystem entwickelt Eigenschaften, die kein einzelner Knoten allein besitzt (**Emergenz**).

### Biologie & Neurowissenschaft — *Signalweiterleitung & Synchronisation*
Nervennetze und biologische Taktgeber (z. B. Herzmuskelzellen oder neuronale Oszillationen) verarbeiten Information nicht durch statische Tabellen, sondern durch zeitlich gekoppelte Wellenmuster und Phasensynchronisation zwischen benachbarten Zellen.

---

## 2. IT, Numerik, Machine Learning & Verteilte Systeme

### Numerische Informatik — *Warum symplektische Integration (Velocity Verlet)?*
Naive Simulationsverfahren (wie das einfache Euler-Verfahren) erzeugen künstliche Energie aus dem Nichts: Nach wenigen tausend Schritten explodiert das System numerisch.

UNED nutzt daher den **Velocity-Verlet-Algorithmus**:
1. Halbschritt Geschwindigkeit: $v_i(t + \frac{\Delta t}{2}) = v_i(t) + \frac{\Delta t}{2} a_i(t)$
2. Vollschritt Position: $x_i(t + \Delta t) = x_i(t) + \Delta t \cdot v_i(t + \frac{\Delta t}{2})$
3. Neuberechnung der Kräfte: $a_i(t + \Delta t) = f(\mathbf{x}(t + \Delta t))$
4. Halbschritt Geschwindigkeit: $v_i(t + \Delta t) = v_i(t + \frac{\Delta t}{2}) + \frac{\Delta t}{2} a_i(t + \Delta t)$

**Eigenschaften im Code:**
- **Symplektisch:** Die Gesamtenergie driftet auch nach Millionen von Schritten nicht weg.
- **Exakt zeitumkehrbar:** Ein Vorwärtsschritt und ein Rückwärtsschritt heben sich bis auf Gleitkomma-Rundung auf.
- **Rechenkomplexität:** $O(N + |E|)$ pro Zeitschritt (linear in der Anzahl der Knoten und Verbindungen).

### Machine Learning & KI — *Kontinuierliche Informationsverarbeitung*
Statt Informationen ausschließlich in diskrete Text-Tokens zu zerlegen, zeigt Stufe 01 das Fundament **kontinuierlicher, energie-erhaltender Dynamik** (verwandt mit *Neural ODEs*, *Hamiltonian Neural Networks* und *Reservoir Computing*):
- Information wird als **Wellen- und Phasenmuster** im Zustandsfeld kodiert.
- Das Netzwerk selbst dient als physikalisches Rechenmedium, das Eingaben über Interferenz verknüpft, ohne Energie zu verschwenden oder in unkontrollierte Gewichte abzudriften.

### Verteilte Systeme & Peer-to-Peer — *Lokalität als Architekturprinzip*
Ein entscheidender Blick auf die Bewegungsgleichung zeigt:
Um den nächsten Zustand von Knoten $i$ zu berechnen, werden **ausschließlich** die Zustände seiner direkten Nachbarn $j \in \mathcal{N}(i)$ benötigt.
- Es ist **kein globaler Koordinator** notwendig.
- Das Rechenmodell ist von Grund auf **dezentral, parallelisierbar und Peer-to-Peer-fähig**.

---

## 3. Verifikationskriterien (Tests in `tests/test_dynamics_resonance.cpp`)

| Invariante | Mathematische Bedingung | Geprüft im Code |
| :--- | :--- | :--- |
| **Balance-Erhaltung** | $|\sum x_i(t)| \le \epsilon$ nach symmetrischem Impuls | Ja (über 5.000+ Schritte) |
| **Energieerhaltung** | $|E(t) - E(0)| / E(0) \le \epsilon_{\text{rel}}$ | Ja (symplektische Stabilität) |
| **Zeitumkehrbarkeit** | Vorwärts $M$ Schritte + Rückwärts $M$ Schritte $\to$ Startzustand | Ja (exakte Rekonstruktion) |
| **Wellenausbreitung** | Lokaler Impuls erreicht entfernte Knoten über Kopplung | Ja (Ring- & Kettentopologie) |
