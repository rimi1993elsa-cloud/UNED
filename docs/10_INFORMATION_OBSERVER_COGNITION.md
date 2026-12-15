# 10 // Erweiterung 06: Information, Beobachter & Kognition

> **Kernsatz:** „Ein Beobachter steht nicht außerhalb der Physik. Er ist ein abgegrenztes, lernfähiges Teilsystem desselben Feldes, das über seine Grenze Information aufnimmt, Überraschung (Fehler) durch Resonanz verringert und Erfahrungen in seiner eigenen Struktur speichert.“

---

## 0. Für alle verständlich: Was ist ein „Beobachter“ in einem physikalischen Feld?

Stellen Sie sich eine Stimmgabel in einem Raum voller Musik vor. Die Stimmgabel hat keine Augen und kein Gehirn – und dennoch beginnt sie exakt dann mitzuschwingen, wenn ihr Ton erklingt. Sie hat die Information aus ihrer Umwelt aufgenommen und in eigene Bewegung übersetzt.

Wenn diese Stimmgabel nun nicht starr aus Metall wäre, sondern ein flexibles Netz aus vielen gekoppelten Punkten (wie in Stufe 02), passiert etwas Bemerkenswertes:
1. **Wahrnehmung (Schnittstelle):** Über seine äußere Grenze spürt das Teilsystem (der *Beobachter*) die Schwingungen seiner *Umwelt*.
2. **Verstehen (Resonanz & Fehlerminimierung):** Das innere Netz passt seinen Zustand an, bis es im Einklang mit dem Signal schwingt – der Unterschied zwischen Umwelt und innerem Modell (die „Überraschung“) sinkt gegen `0`.
3. **Gedächtnis (Strukturelle Spur):** Durch lokale Plastizität (Stufe 02) verändern sich die inneren Verbindungen des Beobachters. Selbst wenn der äußere Reiz wieder verschwindet, bleibt die gelernte Struktur noch lange erhalten.

Kognition ist damit kein unerklärliches Wunder jenseits der Naturgesetze, sondern die nächste logische Stufe aus **Gleichgewicht (00), Resonanz (01) und Plastizität (02)**.

---

## 1. Interdisziplinäre Sicht: Ein Prinzip in allen Disziplinen

### Philosophie & Erkenntnistheorie — *Überwindung der Subjekt-Objekt-Spaltung*
In der klassischen Philosophie standen sich „beobachtendes Subjekt“ und „beobachtete Welt“ oft unverbunden gegenüber. In UNED sind beide Teile desselben gekoppelten Zustandsfeldes, getrennt nur durch eine durchlässige Grenze (Schnittstelle). Wahrnehmung ist immer eine **Wechselwirkung**: Wer beobachtet, wird selbst verändert – und wirkt minimal auf das Beobachtete zurück.

### Mathematik & Informationstheorie — *Entropie, Korrelation & Vorhersagefehler*
Sei ein Gesamtfeld in eine **Umwelt** $E$ und einen **Beobachter** $O$ unterteilt, verbunden über eine Menge von Grenzflächen-Paaren $\mathcal{B} = \{(e_k, o_k)\}$:

1. **Shannon-Entropie der Energieverteilung:**
   Aus den lokalen Knotenenergien $e_i \ge 0$ entsteht eine Wahrscheinlichkeitsverteilung $p_i = e_i / \sum_j e_j$. Die Informationsentropie lautet:
   $$H(p) = -\sum_{p_i > 0} p_i \ln(p_i) \in [0, \ln N], \qquad H_{\text{norm}} = \frac{H(p)}{\ln N} \in [0, 1]$$
   - $H_{\text{norm}} \to 0$: Hochgradig geordnete, lokalisierte Information (z. B. ein klares Signal oder Soliton).
   - $H_{\text{norm}} \to 1$: Maximal verteilte, gleichförmige Energie (thermisches Gleichgewicht / maximale Unsicherheit).

2. **Grenzflächen-Vorhersagefehler (Überraschung / Prediction Error):**
   Die mittlere quadratische Abweichung zwischen Umwelt-Grenzknoten und den korrespondierenden Beobachter-Knoten misst, wie gut der Beobachter seine Umwelt aktuell abbildet:
   $$\varepsilon(t) = \frac{1}{|\mathcal{B}|} \sum_{(e, o) \in \mathcal{B}} \big(x_e(t) - x_o(t)\big)^2$$

3. **Zustands-Korrelation (Resonanz-Abgleich):**
   Die normierte Ähnlichkeit (Kosinus-Ähnlichkeit) zwischen dem Umwelt-Muster $\mathbf{x}_E$ und dem internen Beobachter-Muster $\mathbf{x}_O$ liegt in $[-1, +1]$:
   $$\rho(\mathbf{x}_E, \mathbf{x}_O) = \frac{\mathbf{x}_E \cdot \mathbf{x}_O}{\|\mathbf{x}_E\| \cdot \|\mathbf{x}_O\|}$$

4. **Strukturelles Gedächtnis:**
   Während der Beobachter mit der Umwelt interagiert, verschieben sich seine internen Kopplungsgewichte $K_O(t)$ weg von ihrem Basiswert $K_O^{\text{base}}$. Die Abweichung $\Delta K_O = \|K_O(t) - K_O^{\text{base}}\|_2$ misst die gespeicherte Gedächtnisspur – auch nachdem das Feld wieder in Ruhe liegt.

### Physik & Quantenmechanik — *Messung als Verschränkung von Teilsystemen*
Jede physikalische Messung erfordert eine Kopplung zwischen Messobjekt (Umwelt) und Messgerät (Beobachter). Durch diese Kopplung überträgt sich Information von $E$ nach $O$, sodass die Zustände von $E$ und $O$ korreliert werden.

### Biologie & Neurowissenschaft — *Freie-Energie-Prinzip & Active Inference*
In der modernen theoretischen Neurowissenschaft (Karl Friston) werden lebende, wahrnehmende Organismen über das **Prinzip der freien Energie** beschrieben: Sie halten eine Grenze (Markov-Blanket) zur Umwelt aufrecht und minimieren kontinuierlich die Abweichung (Überraschung) zwischen ihren inneren Zuständen und den eingehenden Sinneseindrücken – teils durch Anpassung des inneren Modells (Wahrnehmung/Lernen), teils durch aktive Rückwirkung (Handlung).

---

## 2. IT, Machine Learning & KI

### Machine Learning — *Kontinuierliche, verkörperte Kognition ohne Token-Zwang*
Statt Eingaben in statische Text-Tokens zu pressen und in isolierten Forward-Passes abzuarbeiten, zeigt `include/uned/observer_field.hpp` ein **verkörpertes, kontinuierliches Kognitionsmodell**:
- **Wahrnehmung** erfolgt über physikalische Kopplung an der Schnittstelle.
- **Lernen** erfolgt rein lokal im Beobachter-Subnetz ohne globales Backpropagation.
- **Gedächtnis** ist keine getrennte Datenbank, sondern direkt in der Geometrie der internen Kopplungen $K_O$ kodiert.

---

## 3. Verifikationskriterien (Tests in `tests/test_observer_cognition.cpp`)

| Invariante | Mathematische / Physikalische Bedingung | Geprüft im Code |
| :--- | :--- | :--- |
| **Entropie-Grenzen** | $H_{\text{norm}} \in [0, 1]$; lokalisiertes Signal $\ll$ gleichverteiltes Feld | Ja |
| **Wahrnehmung & Fehlerabbau** | Vorhersagefehler $\varepsilon(t)$ sinkt signifikant unter Umwelt-Kopplung | Ja |
| **Resonanz-Korrelation** | Beobachter-Zustand korreliert stark positiv ($\rho > 0.85$) mit Umwelt-Muster | Ja |
| **Strukturelles Gedächtnis** | Interner Kopplungs-Abdruck $\Delta K_O > 0$ bleibt nach Reizende erhalten | Ja |
