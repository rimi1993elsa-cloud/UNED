# 02 // Mathematik & Logik: Zustand 0

## 1. Das Prinzip der Variabilität
UNED bindet sich nicht an eine einzelne starre Dimension, Gittergröße oder Zahlenbasis. Ob ein System in 1 Dimension, 3 Dimensionen oder $N = 10^6$ Dimensionen arbeitet – die Struktur des Zustands `0` bleibt identisch.

## 2. Formale Definition des Zustandsraums
Sei $N \in \mathbb{N}$ eine beliebige, endliche Dimension. Jeder Knoten $i \in \{1, \dots, N\}$ eines Systems wird zu einem Zeitpunkt $t$ durch zwei Größen beschrieben:
- **Zustand / Auslenkung:** $x_i(t)$
- **Änderungsrate / Impuls:** $v_i(t) = \dot{x}_i(t)$

Der Gesamtzustand des Systems liegt im Phasenraum:
$$\mathbf{x}(t), \mathbf{v}(t) \in \mathbb{R}^N$$

## 3. Definition des Zustands 0
Der neutrale Gleichgewichtszustand $\mathbf{0}$ ist exakt definiert als:
$$\mathbf{x}(0) = \mathbf{0}, \quad \mathbf{v}(0) = \mathbf{0}$$

## 4. Mathematische Invarianten
1. **Netto-Balance (Null-Drift):**
   $$B(t) = \sum_{i=1}^{N} x_i(t) = 0$$
2. **Energie-Funktional (ungekoppelt):**
   $$E(\mathbf{x}, \mathbf{v}) = \frac{1}{2} \sum_{i=1}^{N} \left( v_i^2 + \omega_i^2 x_i^2 \right)$$
   Es gilt $E(\mathbf{x}, \mathbf{v}) \ge 0$ und $E(\mathbf{0}, \mathbf{0}) = 0$.
3. **Numerische Toleranz ($\epsilon$):**
   Auf realer Hardware mit endlicher Gleitkommagenauigkeit (IEEE 754) wird gegen eine definierte Toleranz $\epsilon > 0$ geprüft:
   $$|B(t)| \le \epsilon \quad \land \quad |E(\mathbf{x}, \mathbf{v})| \le \epsilon$$
