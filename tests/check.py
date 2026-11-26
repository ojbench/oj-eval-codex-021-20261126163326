import itertools
import random
import subprocess
import sys
import time


EXECUTABLE = sys.argv[1] if len(sys.argv) > 1 else "./code"


def run(ys):
    data = str(len(ys)) + "\n" + "".join(
        f"{x} {y}\n" for x, y in enumerate(ys)
    )
    result = subprocess.run(
        [EXECUTABLE], input=data, text=True, capture_output=True, check=True
    )
    return int(result.stdout)


def brute(ys):
    answer = 0
    for left, bottom in enumerate(ys):
        ceiling = float("inf")
        for top in ys[left + 1:]:
            if bottom < top < ceiling:
                answer += 1
                ceiling = top
    return answer


cases = 0
for n in range(2, 8):
    for ys in itertools.permutations(range(n)):
        assert run(ys) == brute(ys), ys
        cases += 1

rng = random.Random(2981)
for _ in range(500):
    ys = rng.sample(range(10**9), rng.randrange(2, 150))
    assert run(ys) == brute(ys), ys
    cases += 1
print(f"Passed {cases} exhaustive and randomized checks.")

n = 200000
large_cases = [
    ("increasing", list(range(n)), n - 1),
    ("decreasing", list(range(n - 1, -1, -1)), 0),
    ("quadratic answer", list(range(n // 2 - 1, -1, -1))
     + list(range(n - 1, n // 2 - 1, -1)), (n // 2) ** 2),
    ("random", rng.sample(range(10**9), n), None),
]
for name, ys, expected in large_cases:
    start = time.monotonic()
    actual = run(ys)
    if expected is not None:
        assert actual == expected, (name, actual, expected)
    print(f"{name}: answer={actual}, elapsed={time.monotonic() - start:.3f}s")
