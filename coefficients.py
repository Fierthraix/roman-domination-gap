"""Count unlabeled graphs at deficits 0 and 1 by original degree.
No external libraries needed. Form ordinary generating series truncated at N.
"""
import argparse
from pathlib import Path
from collections import Counter
from itertools import combinations_with_replacement

def count(n):
    # A monomial is stored as its exponent. Repetitions encode multiplicities.
    tight = {0: [0, 1, 2], 1: list(range(0, n+1, 2)), 2: [0, 4, 5]}
    exceptional = {0: list(range(3, n+1)), 1: []}
    for d in range(2, n+1):
        if d > 2:
            tight[d] = [0, d+2] if d % 2 == 0 else [0]
        exceptional[d] = [d+1]  # clique
    cycles = [6, 7, 8] + [a+b for a,b in combinations_with_replacement((3,4,5), 2)]
    for m in cycles:
        if m <= n:
            exceptional[2].append(m)
            exceptional[m-3].append(m)  # complementary shape
    zero, one = Counter({0:1}), Counter()
    def add_product(dest, poly, exponents):
        for i,c in poly.items():
            for j in exponents:
                if i+j <= n:
                    dest[i+j] += c
    for d in range(n+1):
        new_zero, new_one = Counter(), Counter()
        add_product(new_zero, zero, tight[d])
        add_product(new_one, one, tight[d])
        add_product(new_one, zero, exceptional[d])
        zero, one = new_zero, new_one
    return zero, one

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('N', type=int, nargs='?', default=50)
    n = p.parse_args().N
    if n < 0:
        p.error("N must be nonnegative")
    zero, one = count(n)
    for row in Path(__file__).with_name("counts.txt").read_text().splitlines()[1:]:
        i, _, a, b = map(int, row.split()[:4])
        if i <= n and (zero[i], one[i]) != (a,b):
            raise ArithmeticError(f"exhaustive check disagrees at order {i}")
    print("order  equality  deficit_one")
    for i in range(n+1):
        print(i, zero[i], one[i], sep="  ")
