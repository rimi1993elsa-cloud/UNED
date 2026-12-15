# 08 // Erweiterung 04: Raumzeit, Kausalität & emergente Geometrie

> **Kernsatz:** „Raum ist kein leerer Behälter, in dem Dinge liegen. Abstand und Zeit entstehen erst aus der Stärke der Verbindung zwischen Knoten – und Kausalität ist die Geschwindigkeit, mit der eine Störung dieses Netz durchläuft.“

---

## 0. Für alle verständlich: Wie entsteht Raum ohne Metermaß?

Stellen Sie sich vor, es gäbe keine Landkarte und kein Lineal – nur Menschen, die sich Nachrichten weiterreichen. Zwei Personen, die direkt und eng miteinander verbunden sind, tauschen eine Nachricht fast sofort aus: Sie sind sich **nah**. Zwei Personen, zwischen denen zehn Zwischenstationen mit schwacher Verbindung liegen, brauchen viel länger: Sie sind **weit entfernt**.

Wenn sich die Verbindungen zwischen zwei Orten plötzlich verstärken (z. B. durch eine neue direkte Brücke), verkürzt sich die Reisezeit – der effektive Raum zwischen ihnen ist **geschrumpft**, ohne dass sich irgendein äußerer Behälter bewegt hat.

Genau das ist **Stufe 04** in UNED:
1. **Abstand aus Verbindung:** Zwei Knoten haben keinen fest einprogrammierten Koordinaten-Abstand. Ihre effektive Nähe ergibt sich direkt aus ihrer Kopplungsstärke $K_{ij}$.
2. **Kausalitätskegel (Endliche Geschwindigkeit):** Ein Impuls an einem Ort kann nicht augenblicklich überall gleichzeitig sein. Er breitet sich Schritt für Schritt über lokale Verbindungen aus. Alles außerhalb dieser Wellenfront ist kausal noch völlig unberührt (Zustand `0`).
3. **Dynamische Geometrie:** Ändern sich die Verbindungen (wie in Stufe 02 durch lokale Plastizität), verändert sich die gesamte Geometrie des Raumes mit – Materie/Bindung und Raumgeometrie sind untrennbar miteinander verknüpft.

---

## 1. Interdisziplinäre Sicht: Ein Prinzip in allen Disziplinen

### Philosophie & Gesellschaft — *Relationaler Raum statt starrer Behälter*
Schon Gottfried Wilhelm Leibniz vertrat die Idee, dass Raum kein absoluter, leerer Kasten ist, sondern das **Gefüge der Beziehungen** zwischen Dingen. Übertragen auf menschliche Gesellschaften bedeutet das: Echte Nähe entsteht nicht allein durch geografische Kilometer, sondern durch die Dichte und Verlässlichkeit von Bindungen und Informationsflüssen.

### Mathematik — *Emergente Metrik & Geodäten auf Graphen*
Sei ein symmetrischer, nicht-negativer Kopplungsgraph $G = (V, E, K)$ mit $K_{ij} = K_{ji} > 0$ gegeben.

1. **Lokale Kantenlänge (charakteristische Laufzeit):**
   In einem System gekoppelter Oszillatoren ($\ddot{x}_i = -\omega_i^2 x_i + \sum K_{ij}(x_j - x_i)$) skaliert die lokale Wellengeschwindigkeit entlang einer Bindung mit $\sqrt{K_{ij}}$. Die effektive lokale Distanz zwischen zwei direkt verbundenen Knoten $i$ und $j$ lautet daher:
   $$d_{\text{eff}}(i, j) = \frac{1}{\sqrt{K_{ij}}}$$
   - Starke Kopplung ($K_{ij}$ groß) $\implies$ kleiner effektiver Abstand (hohe Nähe).
   - Schwache Kopplung ($K_{ij}$ klein) $\implies$ großer effektiver Abstand (geringe Nähe).
   - Keine Kopplung ($K_{ij} = 0$) $\implies$ $d_{\text{eff}}(i, j) = \infty$ (direkt getrennt).

2. **Emergente geodätische Distanz $D(u, v)$:**
   Der kürzeste Weg (Geodäte) zwischen zwei beliebigen Knoten $u$ und $v$ ist das Minimum der Summe aller lokalen Kantenlängen über alle Pfade $P$ von $u$ nach $v$:
   $$D(u, v) = \min_{P: u \leadsto v} \sum_{(i, j) \in P} \frac{1}{\sqrt{K_{ij}}}$$

3. **Mathematische Metrik-Axiome:**
   Weil $K_{ij} = K_{ji} > 0$, erfüllt $D(u, v)$ auf jeder zusammenhängenden Komponente exakt alle Axiome eines metrischen Raums:
   - **Identität:** $D(u, u) = 0$
   - **Positivität:** $D(u, v) > 0$ für $u \ne v$
   - **Symmetrie:** $D(u, v) = D(v, u)$
   - **Dreiecksungleichung:** $D(u, w) \le D(u, v) + D(v, w)$

### Physik, Relativität & Quantengravitation — *Kausalitätskegel & Krümmung*
- **Endliche Signalgeschwindigkeit (Lieb-Robinson-Schranke):** In jedem lokal gekoppelten System existiert eine effektive Maximalgeschwindigkeit $v_{\max}$, mit der sich eine Störung ausbreiten kann. Ereignisse außerhalb des Kausalitätskegels ($D(s, j) > v_{\max} \cdot t$) bleiben bis auf exponentiell kleine Ausläufer kausal getrennt.
- **Wechselwirkung von Bindung und Geometrie:** In der Allgemeinen Relativitätstheorie krümmt Energie/Materie die Raumzeit, und die gekrümmte Raumzeit lenkt die Bewegung von Wellen und Teilchen. In UNED entsteht genau diese Rückkopplung aus den Stufen 01, 02 und 04:
  - **Stufe 02** verändert die lokalen Kopplungen $K_{ij}(t)$ anhand der Feldaktivität.
  - **Stufe 04** zeigt, dass diese Änderung von $K_{ij}$ die effektive Metrik $D(u, v)$ und die realen Signallaufzeiten direkt verändert.

### Chemie & Biologie — *Laufzeiten in Molekülen & Nervenbahnen*
In biologischen und chemischen Netzwerken bestimmen Bindungsstärken und Leitungsgeschwindigkeiten (z. B. Myelinisierung von Nervenfasern), wie schnell ein Reiz von einem Ort zum anderen gelangt. Eine verstärkte synaptische oder leitende Verbindung verkürzt die effektive „funktionale Distanz“ im Organismus.

---

## 2. IT, Verteilte Systeme & Machine Learning

### Informatik & Graphentheorie — *Effiziente Geodäten-Berechnung*
Die Berechnung aller emergenten Distanzen von einem Quellknoten $s$ erfolgt in `include/uned/spacetime_metric.hpp` deterministisch mit dem Dijkstra-Algorithmus in $O((N + |E|) \log N)$ unter Verwendung reiner C++17-Standardcontainer (`std::priority_queue`, `std::vector`).

### Verteilte Systeme — *Latenz als Raum & Kausale Ordnung*
In verteilten P2P-Netzwerken (wie in Stufe 03) ist der reale Abstand zwischen zwei Servern nicht ihre Luftlinie, sondern ihre **Netzwerklatenz**. Kausalität (Lamport-Uhren, Vektoruhren, „Happens-Before“-Relation) wird exakt durch den Kausalitätskegel bestimmt: Ein Ereignis $A$ kann Ereignis $B$ nur beeinflussen, wenn eine Nachricht innerhalb der verstrichenen Zeit über das Kopplungsnetz ankommen kann.

### Machine Learning & Graph Neural Networks (GNNs) — *Rezeptive Felder*
In Graph-basierten ML-Modellen entspricht der Kausalitätskegel dem **rezeptiven Feld** (Message-Passing-Horizont) nach $t$ Zeitschritten: Information kann in begrenzter Zeit nur eine begrenzte effektive Graph-Distanz überwinden. Durch adaptive Kopplung (Stufe 02) lernt das System selbst, semantisch verwandte Knoten geometrisch „näher zusammenzurücken“.

---

## 3. Verifikationskriterien (Tests in `tests/test_spacetime_causality.cpp`)

| Invariante | Mathematische / Physikalische Bedingung | Geprüft im Code |
| :--- | :--- | :--- |
| **Metrik-Axiome** | Identität ($D(i,i)=0$), Symmetrie ($D(i,j)=D(j,i)$), Dreiecksungleichung | Ja (exakt auf Kette, Ring & gewichtetem Graph) |
| **Kausalitätskegel** | Entfernte Knoten bleiben zu frühen Zeiten im Zustand `0` ($|x_j| < \theta$) | Ja (über reale Velocity-Verlet-Dynamik) |
| **Monotone Kausalität** | Größere emergente Distanz $\implies$ spätere empirische Ankunftszeit $t_{\text{arr}}$ | Ja (streng monoton entlang der Kette) |
| **Dynamische Krümmung** | Verstärkung lokaler Kopplung $K_{ij}$ verkürzt sowohl $D(a,b)$ als auch $t_{\text{arr}}(a \to b)$ | Ja (direkter Vorher/Nachher-Beweis) |
