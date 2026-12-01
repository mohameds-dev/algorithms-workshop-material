# Week 15, Day 1 (December 1, 2026)

## Today

Today we start Number Theory with the **Greatest Common Divisor (GCD)** and **Extended GCD**:
1. **Building GCD Intuition:** Thinking of GCD as the largest common building block or measurable bucket for two integers.
2. **Problem 1: Largest Square Tile** - Finding the largest square tile that perfectly covers an $L \times W$ rectangle with no cutting or leftover space.
3. **Problem 2: Potion-Making** ([Codeforces 1525A](https://codeforces.com/problemset/problem/1525/A)) - Reducing an integer ratio to its smallest total bottle count using GCD.
4. **The Recursive Euclidean Algorithm:** Why $\gcd(a, b) = \gcd(b, a \bmod b)$, rectangle tiling intuition, code, and inductive correctness proof.
5. **Extended GCD (Table Method):** Answering *"how many $a$ and how many $b$ do we need to get $g$?"* ($ax + by = g$) using the 5-column table (`step index`, `r`, `q`, `x`, `y`).
6. **Problem 3: Modular Multiplicative Inverse** - Framing `(value * x) mod mod == 1` into Extended GCD terms (`value * x + mod * y = 1`), solving by hand with the 5-column table, and implementing `mod_inverse(value, mod)`.

You can write and test your code without local setup using the [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/)).

---

## Session Resources

- **Potion-Making:** [Codeforces 1525A](https://codeforces.com/problemset/problem/1525/A)
- **Visualizing the Euclidean Algorithm:** [YouTube Video](https://www.youtube.com/watch?v=Jwf6ncRmhPg)
- **Canonical GCD & Extended GCD Code:** [Euclidean Algorithm Implementation](../algorithm_implementation/euclidean-algorithm/README.md)
- **Modular Inverse Application (Course Review):** [Extended Euclid Guide](../misc_references/leiss-exam2-review.md#7-extended-euclidean-algorithm-modular-multiplicative-inverse)
- **Online IDE:** [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/))

---

<details>
<summary>1. Building GCD Intuition: The Greatest Building Block</summary>

### What is GCD?

The **Greatest Common Divisor (GCD)** of two integers $a$ and $b$ (also called **HCF**, Highest Common Factor, or informally the greatest common factor/denominator for reducing integer ratios) is the **largest positive integer $g$** that divides both $a$ and $b$ evenly with zero remainder.

> GCD is defined **strictly on integers**. Every quantity, divisor, and quotient we work with here is an integer.

### Two Ways to Picture It

1. **The Greatest Common Building Block:**
   Imagine two wooden planks of integer lengths $a = 12$ and $b = 8$. You want a single standard building block of integer length $g$ that can build **both** planks end-to-end with no cutting and no overhang:
   - Block size $1$: builds $12$ ($12$ blocks) and $8$ ($8$ blocks). Always works!
   - Block size $2$: builds $12$ ($6$ blocks) and $8$ ($4$ blocks). Works!
   - Block size $4$: builds $12$ ($3$ blocks) and $8$ ($2$ blocks). Works!
   - Anything bigger ($5, 6, 7, 8$): fails to divide both cleanly.
   - So $\gcd(12, 8) = 4$ is the **largest shared building block**.

2. **The Measurable Bucket of Two Quantities:**
   Imagine you have two containers holding $a$ liters and $b$ liters, and you want one unmarked measuring bucket of size $g$ that can scoop out **both** $a$ liters and $b$ liters in an exact whole number of scoops with nothing left over. The largest bucket size that works is $g = \gcd(a, b)$.

### Quick Edge Cases

- **One zero ($\gcd(a, 0)$ for $a > 0$):** Every positive integer divides $0$ ($0$ scoops), and the largest divisor of $a$ is $a$ itself, so $\gcd(a, 0) = a$.
- **Coprime numbers ($\gcd(a, b) = 1$):** When two numbers share no common building block larger than $1$ (such as $7$ and $5$), the best you can do is unit size $1$.

</details>

---

<details>
<summary>2. Problem 1: Largest Square Tile for an L x W Rectangle</summary>

### Problem Statement

You are given a rectangular floor of positive integer dimensions $L \times W$. You want to tile the entire floor using identical $s \times s$ square tiles of **integer side length** $s$, with:
- No breaking or cutting tiles,
- No overlapping tiles, and
- No uncovered gaps or excess overhang.

Find the **largest possible integer side length** $s$. (Note: an integer solution always exists for any positive integers $L \ge 1$ and $W \ge 1$.)

### Starter Code

```py
def gcd(a: int, b: int) -> int:
    # Step 1: Base case when b == 0
    # Step 2: Recursive step

    # (Alternative) iterative approach: get r and update a, b every iteration - exit on base case condition O(log(max(a, b)))

    # (Naive Alternative) O(max(a, b)) approach to find the greatest divisible i

    pass


def largest_square_tile(length: int, width: int) -> int:
    # Return the largest integer side length s
    pass


assert largest_square_tile(35, 15) == 5
assert largest_square_tile(12, 8) == 4
assert largest_square_tile(100, 100) == 100
assert largest_square_tile(8, 12) == 4
assert largest_square_tile(89, 17) == 1
assert largest_square_tile(1680, 640) == 80
assert largest_square_tile(100, 25) == 25
assert largest_square_tile(10, 10) == 10
assert largest_square_tile(1, 7) == 1
assert largest_square_tile(240, 46) == 2
print("Looks correct!")
```

### Hints

<details>
<summary>Hints</summary>

1. Test small values: for a $12 \times 8$ rectangle, why does $s = 1$ work, why does $s = 2$ work, and why does $s = 3$ fail?
2. Along the length $L$, placing tiles side by side requires $s$ to divide $L$ with zero remainder.
3. Along the width $W$, placing rows of tiles requires $s$ to divide $W$ with zero remainder.
4. You need the largest integer $s$ that divides both $L$ and $W$ evenly: $s = \gcd(L, W)$.

</details>

### Solution Idea

<details>
<summary>Solution Idea</summary>

1. A $1 \times 1$ square tile ($s = 1$) always covers an $L \times W$ floor cleanly using $L \cdot W$ tiles, so an integer solution is guaranteed to exist.
2. For $s \times s$ squares to cover length $L$ without cutting or overhang, $L$ must be a multiple of $s$ ($L \bmod s = 0$).
3. For them to cover width $W$ cleanly, $W$ must also be a multiple of $s$ ($W \bmod s = 0$).
4. Thus $s$ must be a common divisor of $L$ and $W$. Maximizing $s$ gives $s = \gcd(L, W)$.
5. Once $s = \gcd(L, W)$ is found, the floor takes $(L / s) \times (W / s)$ tiles in total.

</details>

### Visual Examples and Test Cases

<details>
<summary>Examples and Test Inputs</summary>

- **Example 1:** $L = 12, W = 8$
  - **Expected Output:** `4`
  - **Explanation:** Using $4 \times 4$ tiles fits $12 / 4 = 3$ tiles across and $8 / 4 = 2$ tiles down ($6$ tiles total).
- **Example 2:** $L = 1680, W = 640$
  - **Expected Output:** `80`
  - **Explanation:** $\gcd(1680, 640) = 80$ ($21 \times 8$ grid of $80 \times 80$ squares).
- **Example 3:** $L = 7, W = 5$
  - **Expected Output:** `1`
  - **Explanation:** $7$ and $5$ share no common divisor larger than $1$, so only $1 \times 1$ unit squares work.

</details>

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/largest-square-tile/README.md)
- [Python Solution](../problem_solutions/largest-square-tile/solution.py)
- [C++ Solution](../problem_solutions/largest-square-tile/solution.cpp)

</details>

---

<details>
<summary>3. Problem 2: Potion-Making (Codeforces 1525A)</summary>

### Problem Statement

You have an initially empty cauldron and want to brew a potion that contains **exactly $k\%$** magic essence and $(100 - k)\%$ water, where $k$ is an integer ($1 \le k \le 100$).

In one step, you can pour either **1 liter of magic essence** or **1 liter of water** into the cauldron.

Return the **minimum number of steps** (bottles/liters poured) needed to brew a potion with that exact ratio.

[Codeforces 1525A: Potion-making](https://codeforces.com/problemset/problem/1525/A)

### Starter Code

```py
def gcd(a: int, b: int) -> int:
    pass


def min_potion_steps(k: int) -> int:
    # Step 1: Find common_divisor = gcd(k, 100)
    # Step 2: Cancel out common_divisor from 100
    pass


assert min_potion_steps(3) == 100
assert min_potion_steps(100) == 1
assert min_potion_steps(25) == 4
assert min_potion_steps(50) == 2
assert min_potion_steps(20) == 5
assert min_potion_steps(75) == 4
assert min_potion_steps(1) == 100
print("Looks correct!")
```

### Hints

<details>
<summary>Hints</summary>

1. You can always brew the potion in $100$ steps by pouring $k$ liters of magic essence and $100 - k$ liters of water. When can you scale that down?
2. Write the ratio of essence to total liters as the fraction $\frac{k}{100}$.
3. To keep both the essence liters and total liters as integers while shrinking the total, divide numerator and denominator by their greatest common divisor $g = \gcd(k, 100)$.
4. After cancelling $g$, the reduced denominator $\frac{100}{g}$ is the minimum number of steps.

</details>

### Solution Idea

<details>
<summary>Solution Idea</summary>

1. Suppose we pour $e$ liters of essence and $w$ liters of water ($total = e + w$). The percentage condition requires:
   $$\frac{e}{e + w} = \frac{k}{100}$$
2. Let $g = \gcd(k, 100)$. Dividing both $k$ and $100$ by $g$ cancels out every shared factor:
   $$\frac{k}{100} = \frac{k / g}{100 / g}$$
3. Because $\gcd(k / g, 100 / g) = 1$, this fraction is in lowest terms, meaning no smaller integer denominator can represent the exact same ratio.
4. Therefore, the minimum total number of steps is:
   $$\text{answer} = \frac{100}{\gcd(k, 100)}$$
   using $k / g$ steps of magic essence and $(100 - k) / g$ steps of water.

</details>

### Visual Examples and Test Cases

<details>
<summary>Examples and Test Inputs</summary>

- **Example 1:** `k = 3`
  - **Expected Output:** `100`
  - **Explanation:** $\gcd(3, 100) = 1$. The fraction $\frac{3}{100}$ cannot be reduced, so we need $3$ essence + $97$ water = $100$ steps.
- **Example 2:** `k = 100`
  - **Expected Output:** `1`
  - **Explanation:** $\gcd(100, 100) = 100$. Cancelling $100$ gives $\frac{1}{1}$, so $1$ liter of magic essence is enough.
- **Example 3:** `k = 25`
  - **Expected Output:** `4`
  - **Explanation:** $\gcd(25, 100) = 25$. $\frac{25}{100} = \frac{1}{4}$, so $1$ essence + $3$ water = $4$ steps.

</details>

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/potion-making/README.md)
- [Python Solution](../problem_solutions/potion-making/solution.py)
- [C++ Solution](../problem_solutions/potion-making/solution.cpp)

</details>

---

<details>
<summary>4. The Recursive Euclidean Algorithm</summary>

### Geometric Intuition: Tiling Away the Larger Side

Reference video: [Visualizing the Euclidean Algorithm (YouTube)](https://www.youtube.com/watch?v=Jwf6ncRmhPg)

Think back to Problem 1 (tiling an $a \times b$ rectangle with $a \ge b > 0$):
1. Along the longer side $a$, fit as many $b \times b$ squares as possible ($q = \lfloor a / b \rfloor$ squares).
2. After placing those $b \times b$ squares, the leftover uncovered strip has dimensions $b \times (a \bmod b)$.
3. Any square tile of side $g$ that tiles both $b$ and the leftover $r = a \bmod b$ automatically tiles the $q$ squares of size $b \times b$ as well, so it tiles the entire $a \times b$ rectangle!
4. That means we can discard all the full $b \times b$ squares and keep solving the exact same problem on the smaller leftover rectangle:
   $$\gcd(a, b) = \gcd(b, a \bmod b)$$
5. When the leftover strip reaches $0$, the current side length divides everything cleanly, so we stop and return it.

### Quick Trace: `gcd(48, 18)`

1. `gcd(48, 18)`: $48 = 2 \cdot 18 + 12 \implies$ call `gcd(18, 12)`
2. `gcd(18, 12)`: $18 = 1 \cdot 12 + 6 \implies$ call `gcd(12, 6)`
3. `gcd(12, 6)`: $12 = 2 \cdot 6 + 0 \implies$ call `gcd(6, 0)`
4. `gcd(6, 0)`: second argument is `0`, return `6`!

### Pseudocode

```text
function gcd(a, b):
    if b == 0:
        return a
    return gcd(b, a mod b)
```

### Correctness Proof

- **Claim:** For all integers $a \ge 0$ and $b \ge 0$ (not both $0$), `gcd(a, b)` returns the greatest common divisor of $a$ and $b$.
- **Base case:** When $b = 0$, every integer divides $0$, and the largest positive integer dividing $a$ is $a$. The `if b == 0` branch returns $a$.
- **Assume:** For any pair $(b, r)$ with $0 \le r < b$, `gcd(b, r)` returns $\gcd(b, r)$.
- **Show:** For $b > 0$, write $a = q \cdot b + r$ where $r = a \bmod b$ and $0 \le r < b$.
  - Any integer $d$ that divides both $a$ and $b$ must also divide $r = a - q \cdot b$, so $d$ is a common divisor of $b$ and $r$.
  - Any integer $d$ that divides both $b$ and $r$ must also divide $a = q \cdot b + r$, so $d$ is a common divisor of $a$ and $b$.
  - Since $(a, b)$ and $(b, r)$ have the exact same common divisors, they have the exact same greatest common divisor: $\gcd(a, b) = \gcd(b, r)$.
  - By the inductive assumption, `gcd(b, a mod b)` returns $\gcd(b, r) = \gcd(a, b)$.

### Complexity Analysis

- **Time Complexity:** $O(\log(\min(a, b)))$.
  - Why? Every two steps, the remainder drops by at least half: if $b \le a / 2$, then $a \bmod b < b \le a / 2$ immediately; if $b > a / 2$, then $a \bmod b = a - b < a / 2$ in one step.
- **Space Complexity:** $O(\log(\min(a, b)))$ recursive call frames (or $O(1)$ if written with a `while` loop).

### Code Links

- [Canonical Implementation and Notes](../algorithm_implementation/euclidean-algorithm/README.md)
- [Python Implementation](../algorithm_implementation/euclidean-algorithm/solution.py)
- [C++ Implementation](../algorithm_implementation/euclidean-algorithm/solution.cpp)

</details>

---

<details>
<summary>5. Extended GCD: How Many a and How Many b Give g?</summary>

### From Bucket Size to Bucket Counts

Regular GCD finds the largest measurable unit $g = \gcd(a, b)$.
Now suppose you actually have two containers of size $a$ and $b$, and you want to **produce** $g$ liters by adding or subtracting whole multiples of $a$ and $b$:

> **Question:** How many $a$'s ($x$) and how many $b$'s ($y$) do we need to get $g$?
> $$a \cdot x + b \cdot y = g$$

This equation is **Bezout's identity**, and integers $x, y$ always exist! (One of $x$ or $y$ may be negative, meaning you pour out or subtract that container rather than adding it.)

---

### The 5-Column Table Method

We can find $g$, $x$, and $y$ in one clean forward pass using a table with five columns:
- `i` (step index)
- `r` (current remainder)
- `q` (quotient from the previous two remainders)
- `x` (multiplier for $a$)
- `y` (multiplier for $b$)

#### Formulas to Memorize

1. **Invariant at every row $i$:**
   $$r_i = a \cdot x_i + b \cdot y_i$$
2. **Initial two rows ($i = 0$ and $i = 1$):**

   | `i` | `r` | `q` | `x` | `y` | Check ($ax_i + by_i = r_i$) |
   | :-: | :-: | :-: | :-: | :-: | :--- |
   | `0` | $a$ | - | `1` | `0` | $a(1) + b(0) = a$ |
   | `1` | $b$ | - | `0` | `1` | $a(0) + b(1) = b$ |

3. **Step formulas for every row $i \ge 2$:**
   - **Quotient:**
     $$q_i = \left\lfloor \frac{r_{i-2}}{r_{i-1}} \right\rfloor$$
   - **Remainder:**
     $$r_i = r_{i-2} \bmod r_{i-1} = r_{i-2} - q_i \cdot r_{i-1}$$
   - **Update $x$ and $y$ using the exact same rule (`two rows up - q * one row up`):**
     $$x_i = x_{i-2} - q_i \cdot x_{i-1}$$
     $$y_i = y_{i-2} - q_i \cdot y_{i-1}$$

4. **Stopping condition:** Stop as soon as $r_k = 0$. Read your answer from the **row right above it ($k - 1$)**:
   $$g = r_{k-1}, \quad x = x_{k-1}, \quad y = y_{k-1}$$

#### Why Does the Invariant Always Hold?

If $r_{i-2} = a x_{i-2} + b y_{i-2}$ and $r_{i-1} = a x_{i-1} + b y_{i-1}$, then subtracting $q_i$ times row $i - 1$ from row $i - 2$ gives:
$$r_i = r_{i-2} - q_i r_{i-1} = a(x_{i-2} - q_i x_{i-1}) + b(y_{i-2} - q_i y_{i-1}) = a x_i + b y_i$$
Applying the same linear operation to `r`, `x`, and `y` keeps $r_i = ax_i + by_i$ true at every step.

---

### Worked Example 1: $a = 35, b = 15$

| `i` | `r` | `q` | `x` | `y` | Check ($35 x_i + 15 y_i = r_i$) |
| :-: | :-: | :-: | :-: | :-: | :--- |
| `0` | `35` | - | `1` | `0` | $35(1) + 15(0) = 35$ |
| `1` | `15` | - | `0` | `1` | $35(0) + 15(1) = 15$ |
| `2` | `5` | `2` | `1` | `-2` | $35(1) + 15(-2) = 5$ |
| `3` | `0` | `3` | `-3` | `7` | $35(-3) + 15(7) = 0$ |

- Row `2` details: $q_2 = \lfloor 35 / 15 \rfloor = 2$, $r_2 = 35 - 2(15) = 5$, $x_2 = 1 - 2(0) = 1$, $y_2 = 0 - 2(1) = -2$.
- Row `3` hits $r_3 = 0$, so we read **row `2`**: $g = 5$, $x = 1$, $y = -2$.
- **Bucket meaning:** Fill the $35$-liter container **$1$ time** and subtract the $15$-liter bucket **$2$ times**: $35(1) + 15(-2) = 5$.

---

### Worked Example 2: $a = 240, b = 46$

| `i` | `r` | `q` | `x` | `y` | Check ($240 x_i + 46 y_i = r_i$) |
| :-: | :-: | :-: | :-: | :-: | :--- |
| `0` | `240` | - | `1` | `0` | $240(1) + 46(0) = 240$ |
| `1` | `46` | - | `0` | `1` | $240(0) + 46(1) = 46$ |
| `2` | `10` | `5` | `1` | `-5` | $240(1) + 46(-5) = 10$ |
| `3` | `6` | `4` | `-4` | `21` | $240(-4) + 46(21) = 6$ |
| `4` | `4` | `1` | `5` | `-26` | $240(5) + 46(-26) = 4$ |
| `5` | `2` | `1` | `-9` | `47` | $240(-9) + 46(47) = 2$ |
| `6` | `0` | `2` | `23` | `-120` | $240(23) + 46(-120) = 0$ |

- Row `6` reaches $r_6 = 0$, so we read **row `5`**:
  $$g = 2, \quad x = -9, \quad y = 47$$
- Verify: $240(-9) + 46(47) = -2160 + 2162 = 2$.
- **Bucket meaning:** Filling the $46$-liter bucket **$47$ times** and emptying the $240$-liter container **$9$ times** measures out **exactly $2$ liters**.

### Code Links

Both the iterative table method (`extended_gcd_table`) and the recursive version (`extended_gcd`) are available here:
- [Canonical Implementation and Notes](../algorithm_implementation/euclidean-algorithm/README.md)
- [Python Implementation](../algorithm_implementation/euclidean-algorithm/solution.py)
- [C++ Implementation](../algorithm_implementation/euclidean-algorithm/solution.cpp)

</details>

---

<details>
<summary>6. Modular Multiplicative Inverse via Extended GCD</summary>

### Problem Statement

Given an integer `value` and a positive modulus `mod`, find an integer $x \in [0, \text{mod} - 1]$ such that:
$$(\text{value} \cdot x) \bmod \text{mod} = 1$$
(written $\text{value} \cdot x \equiv 1 \pmod{\text{mod}}$), or report that no inverse exists (`None` in Python / `-1` in C++).

### Starter Code

```py
def extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    # Table method returning (g, x, y) with a*x + b*y = g
    pass


def mod_inverse(value: int, mod: int) -> int | None:
    # Return x in [0, mod - 1] such that (value * x) % mod == 1, or None
    pass


assert mod_inverse(3, 11) == 4
assert mod_inverse(7, 26) == 15
assert mod_inverse(10, 17) == 12
assert mod_inverse(65536, 32677) == 22443
assert mod_inverse(6, 9) is None
print("Looks correct!")
```

### Hints

<details>
<summary>Hints</summary>

1. Saying $(\text{value} \cdot x) \bmod \text{mod} = 1$ means $\text{value} \cdot x$ differs from $1$ by a multiple of $\text{mod}$.
2. Rewrite the congruence as an Extended GCD equation: $\text{value} \cdot x + \text{mod} \cdot y = 1$.
3. Any linear combination $\text{value} \cdot x + \text{mod} \cdot y$ is divisible by $g = \gcd(\text{value}, \text{mod})$. When can it equal $1$?
4. Run `extended_gcd(value % mod, mod)` to get `(g, x, y)`. If `g != 1` (or `mod <= 1`), no inverse exists.
5. Normalize `x` into $[0, \text{mod} - 1]$ using `x % mod` in Python (or `((x % mod) + mod) % mod` in C++).

</details>

### Framing the Problem into Extended GCD

How do we turn "find $x$ such that $\text{value} \cdot x \equiv 1 \pmod{\text{mod}}$" into the Extended GCD problem from Section 5?

1. **Translate the modulo into an integer equation:**
   $$\text{value} \cdot x \equiv 1 \pmod{\text{mod}} \iff \text{value} \cdot x - 1 = \text{mod} \cdot (-y) \quad \text{for some integer } y$$
   Move $\text{mod} \cdot (-y)$ to the left side:
   $$\text{value} \cdot x + \text{mod} \cdot y = 1$$
2. **Match to Extended GCD ($a \cdot x + b \cdot y = g$):**
   - Plug in $a = \text{value}$ and $b = \text{mod}$.
   - Extended GCD finds $(g, x, y)$ such that $\text{value} \cdot x + \text{mod} \cdot y = g = \gcd(\text{value}, \text{mod})$.
3. **Check existence ($g = 1$):**
   - Every combination $\text{value} \cdot x + \text{mod} \cdot y$ is a multiple of $g$.
   - So reaching $1$ is possible **if and only if $g = \gcd(\text{value}, \text{mod}) = 1$** (`value` and `mod` share no common factor $> 1$).
4. **Normalize $x$ into $[0, \text{mod} - 1]$:**
   - Extended GCD may return a negative $x$. Since adding multiples of $\text{mod}$ does not change $\text{value} \cdot x \pmod{\text{mod}}$:
     - Python: `x % mod`
     - C++: `((x % mod) + mod) % mod`

---

### Solving by Hand (5-Column Table Method)

**Example:** Find the modular inverse of `value = 7` modulo `mod = 26` (solve $7x + 26y = 1$).

| `i` | `r` | `q` | `x` | `y` | Check ($7 x_i + 26 y_i = r_i$) |
| :-: | :-: | :-: | :-: | :-: | :--- |
| `0` | `7` | - | `1` | `0` | $7(1) + 26(0) = 7$ |
| `1` | `26` | - | `0` | `1` | $7(0) + 26(1) = 26$ |
| `2` | `7` | `0` | `1` | `0` | $7(1) + 26(0) = 7$ |
| `3` | `5` | `3` | `-3` | `1` | $7(-3) + 26(1) = 5$ |
| `4` | `2` | `1` | `4` | `-1` | $7(4) + 26(-1) = 2$ |
| `5` | `1` | `2` | `-11` | `3` | $7(-11) + 26(3) = 1$ |
| `6` | `0` | `2` | `26` | `-7` | $7(26) + 26(-7) = 0$ |

1. Stop at row `6` ($r_6 = 0$) and read row `5`: $g = 1$, $x = -11$, $y = 3$.
2. Since $g = 1$, an inverse exists and the raw coefficient of $7$ is $x = -11$.
3. Normalize into $[0, 25]$: $-11 + 26 = \mathbf{15}$.
4. Quick check: $7 \times 15 = 105 = 4 \times 26 + 1 \equiv 1 \pmod{26}$.

*(Tip: If you put the larger number `26` in row `0` and `7` in row `1` to skip the `q = 0` swap row, simply read `y`, the coefficient of `7`, instead of `x`. For a larger exam-style trace with `65536` mod `32677`, see [Extended Euclid Guide](../misc_references/leiss-exam2-review.md#7-extended-euclidean-algorithm-modular-multiplicative-inverse).)*

---

### Solving by Programming

1. If `mod <= 1`, return `None` / `-1`.
2. Reduce `value` into $[0, \text{mod} - 1]$ (`reduced = ((value % mod) + mod) % mod`) so `extended_gcd` always receives non-negative integers.
3. Run `g, x, y = extended_gcd(reduced, mod)`.
4. If `g != 1`, return `None` / `-1`.
5. Return `((x % mod) + mod) % mod` (or `x % mod` in Python).

### Examples and Test Cases

- `mod_inverse(3, 11) == 4` ($3 \times 4 = 12 \equiv 1 \pmod{11}$)
- `mod_inverse(7, 26) == 15` ($7 \times 15 = 105 \equiv 1 \pmod{26}$)
- `mod_inverse(6, 9) -> None / -1` ($\gcd(6, 9) = 3 \ne 1$, so no inverse exists)

> [!NOTE]
> **Real-World Application (RSA Private Key Generation):** In RSA encryption, you pick two primes $p$ and $q$, compute $n = p \cdot q$ and $\phi(n) = (p - 1)(q - 1)$, and choose a public exponent $e$ coprime to $\phi(n)$. The private decryption key $d$ is literally `d = mod_inverse(e, phi_n)` (computed via Extended GCD so that $e \cdot d \equiv 1 \pmod{\phi(n)}$).
>
> **Example:** Let $p = 3, q = 11$, so $n = 33$ and $\phi(n) = 2 \times 10 = 20$. Pick public exponent $e = 3$ ($\gcd(3, 20) = 1$). Since $3 \cdot 7 + 20 \cdot (-1) = 1$, `d = mod_inverse(3, 20) == 7`. Encrypting message $m = 2$ gives $c = 2^3 \bmod 33 = 8$, and decrypting with $d = 7$ recovers $8^7 \bmod 33 = 2$.

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/modular-inverse/README.md)
- [Python Solution](../problem_solutions/modular-inverse/solution.py)
- [C++ Solution](../problem_solutions/modular-inverse/solution.cpp)

</details>
