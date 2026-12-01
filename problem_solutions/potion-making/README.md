# Potion-Making

Codeforces 1525A: https://codeforces.com/problemset/problem/1525/A

- Difficulty: Easy (Codeforces 800)
- Topics: Number Theory, Math, Greatest Common Divisor (GCD)
- Discussed: [Week 15, Day 1](../../weekly_material/week15_day1__gcd_and_extended_gcd.md)

## Summary

You have an empty cauldron and want to brew a potion containing **exactly $k\%$** magic essence and $(100 - k)\%$ water ($1 \le k \le 100$).

In one step, you can pour either $1$ liter of magic essence or $1$ liter of water into the cauldron. Return the **minimum number of steps** (total liters poured) needed to achieve the exact $k\%$ magic essence ratio.

## Hints

<details>
<summary>Hints</summary>

1. If you pour $k$ liters of essence and $100 - k$ liters of water, you get $k\%$ essence in $100$ steps. When can you scale that recipe down to fewer liters?
2. Write the ratio as the fraction $\frac{k}{100}$ and reduce it to lowest terms.
3. Divide both $k$ and $100$ by $g = \gcd(k, 100)$. The reduced denominator $100 / g$ is the minimum total number of liters.

</details>

## Intuition

Suppose you pour $e$ liters of magic essence and $w$ liters of water, for a total of $total = e + w$ steps. We need:
$$\frac{e}{e + w} = \frac{k}{100}$$

1. One valid recipe always uses $e = k$ liters of essence and $w = 100 - k$ liters of water ($100$ steps total).
2. Can we use fewer steps? That means shrinking both the numerator $k$ and denominator $100$ by the same positive integer factor $d$ while keeping both counts as integers!
3. To keep $k / d$ and $100 / d$ as integers, $d$ must divide both $k$ and $100$.
4. To **minimize** the total steps $100 / d$, we want to **maximize** $d$, so $d = \gcd(k, 100)$:
   $$\frac{k}{100} = \frac{k / g}{100 / g}, \quad g = \gcd(k, 100)$$
5. Since dividing by $g$ cancels out every common factor, the fraction is in lowest terms: the minimum total steps is $\frac{100}{\gcd(k, 100)}$ (with $k / g$ steps of essence and $(100 - k) / g$ steps of water).

## Correctness Proof

- **Claim:** The minimum number of steps $e + w$ such that $\frac{e}{e + w} = \frac{k}{100}$ with integers $e \ge 1, w \ge 0$ is $\frac{100}{\gcd(k, 100)}$.
- **Show:**
  1. Let $g = \gcd(k, 100)$, $k' = k / g$, and $m' = 100 / g$. Since $g = \gcd(k, 100)$, $\gcd(k', m') = 1$.
  2. From $\frac{e}{e + w} = \frac{k}{100} = \frac{k'}{m'}$, cross-multiplying gives $e \cdot m' = (e + w) \cdot k'$.
  3. Because $\gcd(k', m') = 1$, $m'$ must divide $e + w$.
  4. Since $e + w \ge 1$, the smallest positive multiple of $m'$ is $m' = 100 / g$.
  5. This minimum is achievable by pouring $e = k'$ liters of essence and $w = m' - k'$ liters of water.

## Solutions

- [Python Solution](solution.py)
- [C++20 Solution](solution.cpp)

## Complexity Analysis

- **Time Complexity:** $O(\log(\min(k, 100)))$ per test case, effectively $O(1)$ since $k \le 100$.
- **Space Complexity:** $O(\log(\min(k, 100)))$ for the recursive `gcd` call stack.
