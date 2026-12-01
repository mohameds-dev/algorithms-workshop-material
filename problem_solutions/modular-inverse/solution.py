def extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    r0, x0, y0 = a, 1, 0
    r1, x1, y1 = b, 0, 1

    while r1 != 0:
        q = r0 // r1
        r0, r1 = r1, r0 - q * r1
        x0, x1 = x1, x0 - q * x1
        y0, y1 = y1, y0 - q * y1

    return r0, x0, y0


def mod_inverse(value: int, mod: int) -> int | None:
    if mod <= 1:
        return None

    # Reduce value into [0, mod - 1] so extended_gcd only sees non-negative inputs
    reduced = value % mod
    g, x, _ = extended_gcd(reduced, mod)
    if g != 1:
        return None

    return x % mod


def test_solution():
    assert mod_inverse(3, 11) == 4
    assert mod_inverse(7, 26) == 15
    assert mod_inverse(10, 17) == 12
    assert mod_inverse(65536, 32677) == 22443
    assert mod_inverse(1, 5) == 1
    assert mod_inverse(18, 11) == 8  # value > mod: 18 * 8 = 144 = 13 * 11 + 1
    assert mod_inverse(-4, 11) == 8  # negative value: -4 * 8 = -32 = -3 * 11 + 1
    assert mod_inverse(6, 9) is None  # gcd(6, 9) = 3 != 1
    assert mod_inverse(0, 7) is None  # gcd(0, 7) = 7 != 1
    assert mod_inverse(4, 1) is None  # mod <= 1 has no inverse

    for value, mod in [(3, 11), (7, 26), (10, 17), (65536, 32677), (18, 11)]:
        inv = mod_inverse(value, mod)
        assert inv is not None
        assert 0 <= inv < mod
        assert (value * inv) % mod == 1


if __name__ == "__main__":
    test_solution()
