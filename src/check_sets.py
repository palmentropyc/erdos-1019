"""Lemma 2 of PROOF.md on random set systems in {1..M} x {1..M} (theta = 0), exact.

Pairs of sets (P_i, Q_i), i = 1..g, with |P_i| + |Q_i| > M, and for i != j P_i, P_j disjoint or Q_i, Q_j disjoint.
pi = largest sum of |P_i| over the i with s in Q_i, chi = largest sum of |Q_i| over the i with r in P_i.
Claim: sum of (|P_i| + |Q_i| - M) <= pi + chi + max(pi, chi) - 2M.
--control claims the bound with min(pi, chi) in place of max(pi, chi); this must fail (exit code 3)."""
import random
import sys

CONTROL = "--control" in sys.argv
if [a for a in sys.argv[1:] if a != "--control"]:
    sys.exit(2)
rnd = random.Random(1019)
count, tight = {}, 0
for M in range(4, 13):
    full = (1 << M) - 1
    for _ in range(40000):
        fam, g = [], rnd.randint(2, 6)
        for _ in range(60):
            if len(fam) == g:
                break
            p = rnd.random()
            P = sum(1 << i for i in range(M) if rnd.random() < p)
            Q = sum(1 << i for i in range(M) if rnd.random() < 1.35 - p)
            if fam and rnd.random() < .7:      # start from the free part, to get larger families
                P0, Q0 = rnd.choice(fam)
                if rnd.random() < .5:
                    P, Q = P & ~P0 & full, Q | Q0
                else:
                    P, Q = P | P0, Q & ~Q0 & full
            if bin(P).count("1") + bin(Q).count("1") <= M:
                continue
            if all(not (P & a) or not (Q & b) for a, b in fam):
                fam.append((P, Q))
        if len(fam) < 2:
            continue
        size = [(bin(P).count("1"), bin(Q).count("1")) for P, Q in fam]
        pi = max(sum(z[0] for z, f in zip(size, fam) if f[1] >> s & 1) for s in range(M))
        chi = max(sum(z[1] for z, f in zip(size, fam) if f[0] >> r & 1) for r in range(M))
        left, right = sum(a + b - M for a, b in size), pi + chi + (min if CONTROL else max)(pi, chi) - 2 * M
        count[len(fam)] = count.get(len(fam), 0) + 1
        tight += left == right
        if left > right:
            print(f"FAILED: Lemma 2, M={M}, sizes {size}, pi={pi}, chi={chi}: {left} > {right}")
            sys.exit(3)
if min(count.get(g, 0) for g in (2, 3, 4)) < 20:
    print("too few families", count)
    sys.exit(2)
print("Lemma 2:", ", ".join(f"{count[g]} families of {g} pairs" for g in sorted(count)) + f"; equality {tight} times")
