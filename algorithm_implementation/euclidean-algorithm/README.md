# Euclidean Algorithm and Extended GCD

- Topics: Number Theory, Greatest Common Divisor (GCD / HCF), Recursion, Bezout's Identity
- Discussed: [Week 15, Day 1](../../weekly_material/week15_day1__gcd_and_extended_gcd.md)

## Overview

Given two non-negative integers $a$ and $b$ (not both zero):
- **Euclidean Algorithm (`gcd`):** Finds $g = \gcd(a, b)$, the largest integer that divides both $a$ and $b$ with zero remainder.
- **Extended Euclidean Algorithm (`extended_gcd` / `extended_gcd_table`):** Finds integers $g, x, y$ satisfying Bezout's identity:
  $$a \cdot x + b \cdot y = g$$

## Correctness Proof (Recursive GCD)

- **Claim:** For all integers $a \ge 0$ and $b \ge 0$ (not both $0$), `gcd(a, b)` returns the greatest common divisor of $a$ and $b$.
- **Base case:** When $b = 0$, every integer divides $0$, and the largest positive integer dividing $a$ is $a$. The function returns $a$.
- **Assume:** For any pair $(b, r)$ with $0 \le r < b$, `gcd(b, r)` returns $\gcd(b, r)$.
- **Show:** For $b > 0$, write $a = q \cdot b + r$ where $r = a \bmod b$ and $0 \le r < b$.
  - Any common divisor $d$ of $a$ and $b$ divides $r = a - q \cdot b$, so $d$ also divides both $b$ and $r$.
  - Conversely, any common divisor $d$ of $b$ and $r$ divides $a = q \cdot b + r$, so $d$ also divides both $a$ and $b$.
  - Thus $(a, b)$ and $(b, r)$ have the exact same set of common divisors, and therefore $\gcd(a, b) = \gcd(b, r)$.
  - By the inductive assumption, `gcd(b, a % b)` returns $\gcd(b, r) = \gcd(a, b)$.

## Solutions

- [Python Implementation](solution.py)
- [C++20 Implementation](solution.cpp)

## Complexity Analysis

- **Time Complexity:** $O(\log(\min(a, b)))$. Every two recursive steps (or table rows), the remainder drops by at least half.
- **Space Complexity:**
  - Recursive `gcd` and `extended_gcd`: $O(\log(\min(a, b)))$ call stack frames.
  - Iterative table method `extended_gcd_table`: $O(1)$ extra space (only two previous rows are needed at any time).
