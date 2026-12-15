# 06 // Erweiterung 02: Adaptation, lokale Plastizität & Emergenz

> **Kernsatz:** „Ein starres System kann nur weiterleiten. Ein lebendiges System verändert seine eigenen Verbindungen dort, wo Resonanz entsteht – und findet durch Homöostase immer wieder ins Gleichgewicht zurück.“

---

## 0. Für alle verständlich: Wie lernt ein System ohne Chef?

Stellen Sie sich eine große grüne Wiese vor, über die Menschen regelmäßig zwischen zwei Orten laufen. Niemand hat einen Weg geplant oder Schilder aufgestellt. Doch dort, wo viele Menschen denselben Pfad nutzen, entsteht von selbst ein fester Trampelpfad. Wege, die niemand mehr nutzt, wachsen mit der Zeit einfach wieder zu.

Genau das ist **Stufe 02** in UNED:
1. **Lokale Plastizität (Trampelpfade):** Wenn zwei verbundene Knoten im Takt schwingen (Resonanz), wird ihre Verbindung stärker. Schwingen sie gegeneinander, lockert sich die Verbindung.
2. **Homöostase (Zuwachsen & Schutz vor Überlastung):** Ohne neue Impulse kehrt jede Verbindung sanft zu ihrem neutralen Grundwert zurück. So friert das System niemals in alten Mustern ein und bleibt dauerhaft lernfähig.
3. **Emergenz (Ordnung aus Freiheit):** Obwohl jeder Knoten nur seine direkten Nachbarn kennt, entstehen im gesamten Netzwerk stabile Gruppen, Muster und Strukturen – ganz ohne zentrale Steuerung.

---

## 1. Interdisziplinäre Sicht: Ein Prinzip in allen Disziplinen

### Philosophie & Gesellschaft — *Selbstorganisation statt Kontrolle*
In zentralistischen Systemen entscheidet eine Spitze, wer mit wem zusammenarbeiten darf. In einem adaptiven System entstehen Bindungen dort, wo echte Resonanz und gemeinsamer Nutzen auftreten. Homöostase verhindert dabei, dass einzelne Verbindungen zu starren Monopolen verkrusten: Strukturen bleiben lebendig, offen und wandelbar.

### Mathematik — *Co-Evolution von Zustand und Topologie*
In Stufe 01 war die Kopplungsmatrix $K$ konstant. In Stufe 02 wird jede Verbindung $K_{ij}(t)$ selbst zu einer dynamischen Größe, die sich rein lokal aus den Zuständen der beiden Endpunkte $i$ und $j$ entwickelt:

$$\dot{K}_{ij}(t) = \eta \cdot \Big( \tanh(x_i(t) \cdot x_j(t)) - \gamma \cdot (K_{ij}(t) - K_{ij}^{\text{base}}) \Big)$$

mit folgenden mathematischen Garantien:
- **Strikte Beschränktheit:** $K_{ij}(t) \in [K_{\min}, K_{\max}]$ mit $K_{\min} \ge 0$.
- **Strikte Symmetrie:** Da $\tanh(x_i x_j) = \tanh(x_j x_i)$, bleibt $K_{ij}(t) = K_{ji}(t)$ zu jedem Zeitpunkt exakt erhalten.
- **Balance-Erhaltung trotz Umstrukturierung:** Weil die Kopplungskräfte $K_{ij}(x_j - x_i)$ und $K_{ji}(x_i - x_j)$ sich paarweise aufheben, bleibt die Netto-Balance $B(t) = \sum_{i=1}^{N} x_i(t) = 0$ auch während aktiver Plastizität und gleichmäßiger Dämpfung $\mu \ge 0$ exakt erhalten.
- **Emergenz-Messung:** Die strukturelle Varianz $\text{Var}(K)$ misst, wie stark sich das Netzwerk aus einem homogenen Zustand ($\text{Var}(K) = 0$) in differenzierte Muster ausdifferenziert hat.

### Physik & Thermodynamik — *Offene Systeme & Attraktoren*
Ein rein geschlossenes, ungedämpftes System (Stufe 01) bewahrt seine Energie für immer und kann nie in einem neuen Zustand zur Ruhe kommen. Sobald ein System sich anpasst und optional eine sanfte, gleichmäßige Dämpfung $\mu \ge 0$ wirkt:
$$\ddot{x}_i = -\omega_i^2 x_i + \sum_{j \in \mathcal{N}(i)} K_{ij}(t) (x_j - x_i) - \mu \dot{x}_i$$
wird es zu einem **offenen thermodynamischen System**. Überschüssige Energie wird kontrolliert abgegeben, sodass das System stabile **Attraktoren** (geordnete Zustände und Bindungsmuster) erreichen kann.

### Chemie — *Dynamische Bindung & Katalyse*
Chemische Netzwerke sind nicht starr: Bindungen bilden sich, verstärken sich bei passender Resonanz (niedrige Aktivierungsenergie) und lösen sich wieder, wenn sich die Umgebung ändert. Die Kopplungsvariable $K_{ij}(t)$ bildet genau diese dynamische Bindungsstärke ab.

### Biologie & Neurowissenschaft — *Hebbian Learning & Synaptische Homöostase*
Die Grundregel der Neurobiologie lautet: *„Neurons that fire together, wire together“* (Donald Hebb).
- Der Term $\tanh(x_i x_j)$ verstärkt Verbindungen zwischen synchron aktiven Knoten und schwächt gegenphasige Verbindungen.
- Der Term $-\gamma (K_{ij} - K_{ij}^{\text{base}})$ entspricht der **synaptischen Homöostase**: Biologische Gehirne skalieren und normalisieren ihre Synapsen laufend, damit das Netz weder überhitzt noch abstirbt.

---

## 2. IT, Machine Learning & Verteilte Systeme

### Informatik & Datenstrukturen — *Strukturelle Symmetrie per Konstruktion*
Im Code (`include/uned/coupling.hpp` und `include/uned/plasticity.hpp`) wird jede ungerichtete Verbindung zwischen zwei Knoten $(a, b)$ über eine zentrale Kantenstruktur verwaltet, die beide Richtungen in der Adjazenzliste atomar synchron hält:
- **Komplexität:** Ein vollständiger Plastizitäts-Update läuft in $O(|E|)$ (linear in der Anzahl der Verbindungen).
- **Zero-Drift:** Keine asymmetrischen Rundungsfehler zwischen $K_{ij}$ und $K_{ji}$.
- **Symmetrische Dämpfung:** Die Dämpfung $\mu$ wird als exakter Halbschritt $v_i \leftarrow v_i \cdot e^{-\frac{1}{2}\mu \Delta t}$ vor und nach dem Velocity-Verlet-Schritt angewendet (Strang-Splitting, 2. Ordnung genau).

### Machine Learning & KI — *Lokales Lernen ohne Backpropagation*
Klassische Deep-Learning-Modelle benötigen eine globale Fehlerfunktion und komplexe Rückwärts-Durchläufe (Backpropagation) über Millionen zentral gespeicherter Gewichte.
Stufe 02 demonstriert ein fundamental anderes Paradigma (**Lokales, physikalisches Lernen**):
- **Rein lokale Regel:** Jede Verbindung benötigt ausschließlich $x_a$ und $x_b$ ihrer beiden Endpunkte – keinerlei globalen Gradienten.
- **Schutz vor katastrophalem Vergessen / Überanpassung:** Begrenzte Aktivierung ($\tanh$) und Homöostase ($\gamma$) verhindern explodierende Gewichte von Grund auf.
- **Kontinuierliche Anpassung (Online Learning):** Das Netzwerk lernt im laufenden Betrieb ohne separate Trainings- und Inferenz-Phasen.

### Verteilte Systeme & P2P-Netzwerke — *Selbstorganisierende Topologien*
In einem dezentralen Netzwerk entspricht $K_{ij}(t)$ der Bandbreite, Priorität oder Vertrauensstärke zwischen zwei Peers:
- Knoten, die kohärente Daten oder Rechenarbeit austauschen, vertiefen automatisch ihre Verbindung.
- Inaktive oder störende Verbindungen werden lokal zurückgefahren – ohne zentrale Routing-Instanz.

---

## 3. Verifikationskriterien (Tests in `tests/test_adaptation_emergence.cpp`)

| Invariante | Mathematische Bedingung | Geprüft im Code |
| :--- | :--- | :--- |
| **Symmetrie-Garantie** | $K_{ij}(t) == K_{ji}(t)$ für alle Kanten nach 1000+ Schritten | Ja (exakt) |
| **Balance-Erhaltung** | $|\sum x_i(t)| \le \epsilon$ trotz aktivem Rewiring & Dämpfung | Ja |
| **Beschränktheit** | $K_{\min} \le K_{ij}(t) \le K_{\max}$ für alle Kanten | Ja |
| **Muster-Emergenz** | Gleichphasige Links wachsen, gegenphasige schrumpfen ($\text{Var}(K) > 0$) | Ja |
| **Homöostase** | Bei Zustand `0` kehren alle $K_{ij}(t) \to K_{ij}^{\text{base}}$ zurück | Ja |
