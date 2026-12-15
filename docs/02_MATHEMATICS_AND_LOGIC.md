# 02 // Mathematik & Logik: Zustand 0

## 1. Das Prinzip der Variabilität
UNED bindet sich nicht an eine einzelne starre Dimension, Gittergröße oder Zahlenbasis. Ob ein System in 1 Dimension, 3 Dimensionen oder $N = 10^6$ Dimensionen arbeitet – die Struktur des Zustands `0` bleibt identisch.

## 2. Formale Definition des Zustandsraums
Sei $N \in \mathbb{N}$ eine beliebige, endliche Dimension und $\mathbb{K}$ ein geeigneter Zahlenkörper (in der Praxis typischerweise $\mathbb{R}$ oder diskrete Approximationen davon).

Jeder Knoten $i \in \{1, \dots, N\}$ eines Systems wird zu einem Zeitpunkt $t$ durch zwei Größen beschrieben:
- **Zustand / Auslenkung:** $x_i(t)$
- **Änderungsrate / Impuls:** $v_i(t) = \dot{x}_i(t)$

Der Gesamtzustand des Systems liegt im Phasenraum:
$$\mathbf{x}(t), \mathbf{v}(t) \in \mathbb{R}^N$$

## 3. Definition des Zustands 0
Der neutrale Gleichgewichtszustand $\mathbf{0}$ ist exakt definiert als:
$$\mathbf{x}(0) = \mathbf{0}, \quad \mathbf{v}(0) = \mathbf{0}$$

## 4. Mathematische Invarianten
Invarianten sind Größen, die überprüfbar sein müssen, damit ein System als mathematisch konsistent gilt:

### A. Netto-Balance (Null-Drift)
Die Summe aller Auslenkungen im geschlossenen System beträgt im Gleichgewicht exakt Null:
$$B(t) = \sum_{i=1}^{N} x_i(t) = 0$$

### B. Energie-Funktional
Mit variablen, knotenspezifischen Eigenfrequenzen $\omega_i \ge 0$ lautet die quadratische Gesamtenergie des ungekoppelten Grundsystems:
$$E(\mathbf{x}, \mathbf{v}) = \frac{1}{2} \sum_{i=1}^{N} \left( v_i^2 + \omega_i^2 x_i^2 \right)$$

Eigenschaften:
1. **Nicht-Negativität:** $E(\mathbf{x}, \mathbf{v}) \ge 0$ für alle Zustände.
2. **Eindeutiges Minimum:** $E(\mathbf{x}, \mathbf{v}) = 0 \iff \mathbf{x} = \mathbf{0} \land \mathbf{v} = \mathbf{0}$ (für $\omega_i > 0$).

### C. Symmetrie & Neutrales Element
In der Algebra ist `0` das neutrale Element der Addition ($a + 0 = a$) und der exakte Mittelpunkt zwischen jedem Element $a$ und seinem Inversen $-a$ ($a + (-a) = 0$). Diese Symmetrie ermöglicht es, gegensätzliche Kräfte, Vektoren oder logische Zustände ohne Informationsverlust zu bilanzieren.

## 5. Numerische Toleranz ($\epsilon$)
Auf realen Computern mit endlicher Gleitkommagenauigkeit (IEEE 754 `float` / `double`) wird exakte Gleichheit gegen eine wohldefinierte Toleranz $\epsilon > 0$ geprüft:
$$|B(t)| \le \epsilon \quad \land \quad |E(\mathbf{x}, \mathbf{v})| \le \epsilon$$
