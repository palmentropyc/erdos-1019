"""All triangulations of the sphere (= saturated planar graphs) with 4..K vertices, up to isomorphism.

They are found by edge flips from one triangulation for each number of vertices (the flip graph is connected, Wagner
1936).  A saturated planar graph with at least 4 vertices is 3-connected, so its embedding is unique up to reflection,
and two of them are isomorphic if and only if the codes below agree; the number of ways to reach the smallest code is
the number of automorphisms.
  triangulations.py K OUTFILE      one line per graph: k, automorphisms, and for each vertex the bit mask of its
                                   earlier neighbours
The numbers of graphs are compared with the known values 1, 1, 2, 5, 14, 50, 233 (OEIS A000109).  Exit code 3: mismatch."""
import sys

KNOWN = {4: 1, 5: 1, 6: 2, 7: 5, 8: 14, 9: 50, 10: 233}


def rotations(faces):
    """cyclic order of the neighbours of each vertex, from oriented faces"""
    nxt = {}
    for a, b, c in faces:
        for x, y, z in ((a, b, c), (b, c, a), (c, a, b)):
            nxt.setdefault(x, {})[y] = z
    return nxt


def code(faces):
    """smallest code over all starting flags, the number of flags that give it, and one numbering that gives it"""
    nxt = rotations(faces)
    prv = {v: {b: a for a, b in d.items()} for v, d in nxt.items()}
    best, hits, order = None, 0, None
    for turn in (nxt, prv):
        for v in turn:
            for w in turn[v]:
                num, first, out, i = {v: 0, w: 1}, {v: w, w: v}, [], 0
                seq = [v, w]
                while i < len(seq):
                    x = seq[i]
                    y = first[x]
                    row = []
                    for _ in range(len(turn[x])):
                        if y not in num:
                            num[y] = len(seq)
                            seq.append(y)
                            first[y] = x
                        row.append(num[y])
                        y = turn[x][y]
                    out.append(tuple(row))
                    i += 1
                out = tuple(out)
                if best is None or out < best:
                    best, hits, order = out, 1, seq
                elif out == best:
                    hits += 1
    return best, hits, order


def flips(faces):
    side = {}
    for f in faces:
        a, b, c = f
        for x, y, z in ((a, b, c), (b, c, a), (c, a, b)):
            side[x, y] = (z, f)
    edges = set(side)
    for x, y in edges:
        if x < y:
            z, f = side[x, y]
            w, g = side[y, x]
            if (z, w) not in edges:
                yield [h for h in faces if h is not f and h is not g] + [(z, x, w), (w, y, z)]


def main():
    if len(sys.argv) != 3 or not 4 <= int(sys.argv[1]) <= 10:
        sys.exit(2)
    start = [(0, 1, 2), (0, 2, 3), (0, 3, 1), (1, 3, 2)]
    lines = []
    for k in range(4, int(sys.argv[1]) + 1):
        if k > 4:                                          # put the new vertex into the first face
            a, b, c = start[0]
            start = start[1:] + [(a, b, k - 1), (b, c, k - 1), (c, a, k - 1)]
        c0, h0, _ = code(start)
        found, todo = {c0: h0}, [start]
        while todo:
            for g in flips(todo.pop()):
                c1, h1, _ = code(g)
                if c1 not in found:
                    found[c1] = h1
                    todo.append(g)
        print(f"{k} vertices: {len(found)} triangulations")
        if len(found) != KNOWN[k]:
            print("FAILED: the known number is", KNOWN[k])
            sys.exit(3)
        for c1, h1 in sorted(found.items()):
            if sum(map(len, c1)) != 6 * k - 12:
                sys.exit(3)
            lines.append(" ".join(map(str, [k, h1] + [sum(1 << j for j in row if j < i) for i, row in enumerate(c1)])))
    with open(sys.argv[2], "w") as fh:
        fh.write("\n".join(lines) + "\n")


main()
