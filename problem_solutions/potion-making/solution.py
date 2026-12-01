import sys


def gcd(a: int, b: int) -> int:
    if b == 0:
        return a
    return gcd(b, a % b)


def min_potion_steps(k: int) -> int:
    common_divisor = gcd(k, 100)
    return 100 // common_divisor


def main():
    input = sys.stdin.readline
    t = int(input())
    for _ in range(t):
        k = int(input())
        print(min_potion_steps(k))


def test_solution():
    assert min_potion_steps(3) == 100
    assert min_potion_steps(100) == 1
    assert min_potion_steps(25) == 4
    assert min_potion_steps(50) == 2
    assert min_potion_steps(20) == 5
    assert min_potion_steps(75) == 4
    assert min_potion_steps(1) == 100


if __name__ == "__main__":
    test_solution()  # Comment this out to run with custom inputs
    # main()
