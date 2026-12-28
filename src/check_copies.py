"""The two kinds of copies of Section 1 of PROOF.md, checked from lists of faces.

Kind 1: a cycle Z and two vertices adjacent to all of Z.  Kind 2: disjoint paths R = r1..ri and Q = s1..sj (i, j >= 2),
r1 and ri adjacent to all of Q, s1 and sj adjacent to all of R.  The program builds the faces, and checks that they form
a sphere (each edge in two faces, each link one cycle, V - E + F = 2), that E = 3V - 6, and that every edge used is
in the list allowed by the definition.  --control uses only r1 (not ri) adjacent to all of Q; it must fail (exit code 3)."""
import sys

CONTROL = "--control" in sys.argv
if [a for a in sys.argv[1:] if a != "--control"]:
    sys.exit(2)


def fail(text):
    print("FAILED:", text)
    sys.exit(3)


def sphere(faces, allowed, name):
    edges, link = {}, {}
    for f in faces:
        if len(set(f)) != 3:
            fail(name + ": degenerate face")
        for x in f:
            y, z = [v for v in f if v != x]
            link.setdefault(x, []).append((y, z))
        for i in range(3):
            e = frozenset((f[i], f[i - 1]))
            edges[e] = edges.get(e, 0) + 1
    if set(edges.values()) != {2}:
        fail(name + ": an edge is not in two faces")
    for x, l in link.items():
        nb = {}
        for y, z in l:
            nb.setdefault(y, []).append(z)
            nb.setdefault(z, []).append(y)
        a = l[0][0]
        prev, cur, steps = None, a, 0
        while True:
            u, v = nb[cur]
            prev, cur = cur, (v if u == prev else u)
            steps += 1
            if cur == a:
                break
        if steps != len(nb):
            fail(name + ": a link is not one cycle")
    V, E, F = len(link), len(edges), len(faces)
    if V - E + F != 2 or E != 3 * V - 6:
        fail(name + ": Euler")
    if not set(edges) <= allowed:
        fail(name + ": edge not provided by the definition")
    return V


pairs = lambda path: {frozenset(p) for p in zip(path, path[1:])}
done = 0
for z in range(3, 12):
    Z = [("z", i) for i in range(z)]
    ok = pairs(Z + Z[:1]) | {frozenset((x, t)) for x in Z for t in "st"}
    done += sphere([(Z[i - 1], Z[i], t) for i in range(z) for t in "st"], ok, f"kind 1, cycle of length {z}") > 0
for i in range(2, 9):
    for j in range(2, 9):
        R, Q = [("r", x) for x in range(i)], [("s", x) for x in range(j)]
        ok = pairs(R) | pairs(Q) | {frozenset((r, s)) for s in Q for r in ((R[0],) if CONTROL else (R[0], R[-1]))}
        ok |= {frozenset((r, s)) for r in R for s in ((Q[0],) if CONTROL else (Q[0], Q[-1]))}
        faces = [(R[x], R[x + 1], s) for x in range(i - 1) for s in (Q[0], Q[-1])]
        faces += [(Q[x], Q[x + 1], r) for x in range(j - 1) for r in (R[0], R[-1])]
        done += sphere(faces, ok, f"kind 2, paths with {i} and {j} vertices") > 0
print(f"{done} copies of the two kinds are triangulated spheres")
