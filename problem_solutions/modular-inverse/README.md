# Modular Multiplicative Inverse

- Difficulty: Easy / Medium
- Topics: Number Theory, Extended Euclidean Algorithm (EGCD), Modular Arithmetic
- Discussed: [Week 15, Day 1](../../weekly_material/week15_day1__gcd_and_extended_gcd.md)

## Summary

Given an integer `value` and a positive modulus `mod`, find an integer `x` in `[0, mod - 1]` such that:

```text
(value * x) % mod == 1
```

If no such integer `x` exists, return `None` (Python) / `-1` (C++).

## Hints

<details>
<summary>Hints</summary>

1. Saying `(value * x) % mod == 1` means `value * x` is `1` plus some integer multiple of `mod`.
2. Rewrite that congruence as a linear equation with two integer unknowns `x` and `y`: `value * x + mod * y = 1`.
3. Compare that directly to Extended GCD (`a * x + b * y = g`), setting `a = value` (or `value % mod`) and `b = mod`.
4. Any combination `value * x + mod * y` is always a multiple of `g = gcd(value, mod)`. So an inverse exists if and only if `g == 1`.
5. If Extended GCD returns a negative `x`, normalize it into `[0, mod - 1]` using `((x % mod) + mod) % mod` (or `x % mod` in Python).

</details>

## Framing the Problem into Extended GCD

Under modulo `mod`, "dividing by `value`" means multiplying by its **modular multiplicative inverse** `x`:

```text
value * x === 1 (mod mod)
```

Two integers have the same remainder modulo `mod` when their difference is a multiple of `mod`. That means:

```text
value * x - 1 = mod * (-y)   for some integer y
```

Rearranging gives the exact Extended GCD equation:

```text
value * x + mod * y = 1
```

Compare this side-by-side with Extended GCD (`a * x + b * y = g`):
1. Set `a = value` (reduced into `[0, mod - 1]`) and `b = mod`.
2. Run Extended GCD to find `(g, x, y)` satisfying `a * x + b * y = g`.
3. **Existence check:** Since `g = gcd(a, mod)` divides both `a` and `mod`, `a * x + mod * y` is always divisible by `g`. Thus `a * x + mod * y = 1` is possible **if and only if `g == 1`**. If `g != 1` (or `mod <= 1`), no inverse exists.
4. **Normalization:** Extended GCD can return a negative `x` (or `x >= mod`). Adding or subtracting multiples of `mod` leaves `(value * x) % mod` unchanged, so `((x % mod) + mod) % mod` gives the unique inverse in `[0, mod - 1]`.

> [!NOTE]
> **Real-World Application (RSA Private Key Generation):** In RSA, given primes `p` and `q` with `n = p * q`, `phi_n = (p - 1) * (q - 1)`, and a public exponent `e` coprime to `phi_n`, the private decryption key `d` is literally `d = mod_inverse(e, phi_n)` via Extended GCD. For example, with `p = 3`, `q = 11` (`n = 33`, `phi_n = 20`) and `e = 3`, `d = mod_inverse(3, 20) = 7` (since `3 * 7 = 21 === 1 (mod 20)`): encrypting `m = 2` gives `2^3 % 33 = 8`, and decrypting gives `8^7 % 33 = 2`.

## By-Hand Method (5-Column EGCD Table)

Example: Find the modular inverse of `value = 7` modulo `mod = 26` (solve `7 * x + 26 * y = 1`).

| `i` | `r` | `q` | `x` | `y` | Check (`7 * x + 26 * y = r`) |
| :-: | :-: | :-: | :-: | :-: | :--- |
| `0` | `7` | - | `1` | `0` | `7(1) + 26(0) = 7` |
| `1` | `26` | - | `0` | `1` | `7(0) + 26(1) = 26` |
| `2` | `7` | `0` | `1` | `0` | `7(1) + 26(0) = 7` |
| `3` | `5` | `3` | `-3` | `1` | `7(-3) + 26(1) = 5` |
| `4` | `2` | `1` | `4` | `-1` | `7(4) + 26(-1) = 2` |
| `5` | `1` | `2` | `-11` | `3` | `7(-11) + 26(3) = 1` |
| `6` | `0` | `2` | `26` | `-7` | `7(26) + 26(-7) = 0` |

1. Stop at row `6` (`r = 0`) and read row `5`: `g = 1`, `x = -11`, `y = 3`.
2. Since `g == 1`, the inverse exists and the raw coefficient of `7` is `x = -11`.
3. Normalize into `[0, 25]`: `-11 + 26 = 15`.
4. Verify: `7 * 15 = 105 = 4 * 26 + 1`, so `105 % 26 == 1`.

(Tip: If you put the larger number `26` in row `0` and `7` in row `1` to skip the `q = 0` swap row, just read `y`, the coefficient of `7`, instead of `x`.)

## Correctness Proof

- **Claim:** `mod_inverse(value, mod)` returns `x` in `[0, mod - 1]` with `(value * x) % mod == 1` if and only if `mod > 1` and `gcd(value, mod) == 1`.
- **Show:**
  1. If `mod <= 1`, no `x` satisfies `(value * x) % mod == 1` because `x % 1 == 0`.
  2. Let `reduced = value % mod` (in `[0, mod - 1]`). Since `value === reduced (mod mod)`, `(value * x) % mod == 1` holds if and only if `(reduced * x) % mod == 1`.
  3. Extended GCD returns `(g, x, y)` with `reduced * x + mod * y = g = gcd(reduced, mod)`.
  4. If `g != 1`, any integer pair `(x', y')` makes `reduced * x' + mod * y'` a multiple of `g > 1`, which cannot equal `1`. Thus returning `None` / `-1` is exact.
  5. If `g == 1`, reducing `reduced * x + mod * y = 1` modulo `mod` gives `(reduced * x) % mod == 1`, and normalizing `x_norm = ((x % mod) + mod) % mod` places `x_norm` inside `[0, mod - 1]` while preserving `(value * x_norm) % mod == 1`.

## Solutions

- [Python Solution](solution.py)
- [C++20 Solution](solution.cpp)

## Complexity Analysis

- **Time Complexity:** `O(log(min(value % mod, mod)))` for the Extended GCD loop.
- **Space Complexity:** `O(1)` auxiliary space using the iterative table method.
