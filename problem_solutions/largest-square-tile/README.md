# Largest Square Tile

- Difficulty: Easy
- Topics: Number Theory, Greatest Common Divisor (GCD), Euclidean Algorithm
- Discussed: [Week 15, Day 1](../../weekly_material/week15_day1__gcd_and_extended_gcd.md)

## Summary

Given a rectangle of positive integer dimensions $L \times W$, find the largest integer side length $s$ of a square tile such that the entire rectangle can be covered using $s \times s$ square tiles with no breaking/cutting, no overlap, and no leftover space.

## Hints

<details>
<summary>Hints</summary>

1. Does a valid integer tile size always exist for positive integers $L$ and $W$? Test $s = 1$.
2. What must be true about $s$ relative to $L$ so the tiles fit along the length with zero gap and zero breaking?
3. What must be true about $s$ relative to $W$?
4. Combine both requirements: you want the largest integer $s$ that divides both $L$ and $W$ evenly.

</details>

## Intuition

1. For positive integers $L$ and $W$, an integer solution **always exists** because $1 \times 1$ unit squares can always cover any $L \times W$ rectangle ($L \cdot W$ tiles total).
2. For an $s \times s$ square tile to cover the length $L$ without hanging over or leaving a gap, $s$ must divide $L$ evenly ($L \bmod s = 0$).
3. Similarly, to cover the width $W$ cleanly, $s$ must divide $W$ evenly ($W \bmod s = 0$).
4. Therefore, $s$ must be a **common divisor** of $L$ and $W$. The largest valid tile side length is the **Greatest Common Divisor**:
   $$s = \gcd(L, W)$$
5. Once $s = \gcd(L, W)$ is chosen, the rectangle uses $(L / s) \times (W / s)$ tiles in total.

## Solutions

- [Python Solution](solution.py)
- [C++20 Solution](solution.cpp)

## Complexity Analysis

- **Time Complexity:** $O(\log(\min(L, W)))$ using the recursive Euclidean algorithm.
- **Space Complexity:** $O(\log(\min(L, W)))$ for the recursive call stack.
