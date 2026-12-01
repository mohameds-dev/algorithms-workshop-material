def gcd(a: int, b: int) -> int:
    if b == 0:
        return a
    return gcd(b, a % b)


def extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    if b == 0:
        return a, 1, 0
    g, prev_x, prev_y = extended_gcd(b, a % b)
    x = prev_y
    y = prev_x - (a // b) * prev_y
    return g, x, y


def extended_gcd_table(a: int, b: int) -> tuple[int, int, int]:
    r_prev, x_prev, y_prev = a, 1, 0
    r_curr, x_curr, y_curr = b, 0, 1

    while r_curr != 0:
        q = r_prev // r_curr
        r_next = r_prev - q * r_curr
        x_next = x_prev - q * x_curr
        y_next = y_prev - q * y_curr

        r_prev, x_prev, y_prev = r_curr, x_curr, y_curr
        r_curr, x_curr, y_curr = r_next, x_next, y_next

    return r_prev, x_prev, y_prev


def test_solution():
    assert gcd(12, 8) == 4
    assert gcd(8, 12) == 4
    assert gcd(240, 46) == 2
    assert gcd(17, 13) == 1
    assert gcd(0, 5) == 5
    assert gcd(5, 0) == 5
    assert gcd(100, 100) == 100

    for a, b, expected_g in [
        (240, 46, 2),
        (46, 240, 2),
        (65536, 32677, 1),
        (12, 8, 4),
        (17, 13, 1),
        (100, 35, 5),
        (5, 0, 5),
        (0, 5, 5),
    ]:
        g_rec, x_rec, y_rec = extended_gcd(a, b)
        assert g_rec == expected_g
        assert a * x_rec + b * y_rec == expected_g

        g_tab, x_tab, y_tab = extended_gcd_table(a, b)
        assert g_tab == expected_g
        assert a * x_tab + b * y_tab == expected_g


if __name__ == "__main__":
    test_solution()
