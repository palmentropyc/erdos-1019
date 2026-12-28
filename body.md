**Statement.** A planar graph with k vertices and 3k − 6 edges is called saturated. Let T(n) = ⌊n²/4⌋ + ⌊(n+1)/2⌋. Erdős asked whether every graph with n vertices and T(n) edges contains a saturated planar subgraph with more than 3 vertices.

**Known.** The answer is yes. It is due to Simonovits (announced by Erdős in 1971; the thesis is unpublished); S. Cambie posted a proof in 2025, and there are Lean proofs. With T(n) − 1 edges there may be no such subgraph. This note does not concern the printed question. It counts the subgraphs that are forced at T(n) edges.

**Result.** A *copy* in G is a subgraph, not necessarily induced, that is a saturated planar graph with at least 4 vertices. N(G) is the number of copies, and f(n) is the least N(G) over all graphs with n vertices and at least T(n) edges. The known theorem says f(n) ≥ 1 for n ≥ 4.

Theorem 1. f(n) = n²/16 + o(n²). The upper bound is explicit: f(n) ≤ (n² + 6n + 5)/16 for n ≥ 5.

Theorem 2. Let 4 | n, n ≥ 8, and let G have at least T(n) edges and contain K_{n/2,n/2}. Then N(G) ≥ n²/16. Equality holds only if G is K_{n/2,n/2} with a perfect matching inside each class.

So for large n one edge more raises the least number of copies from 0 to about n²/16.

**Method.** Upper bound: take the balanced complete bipartite graph and put disjoint edges into both classes, as equally as possible (if 4 does not divide n, two of the edges share a vertex). Each copy is then given by one path in each class.

Lower bound: we use two kinds of copies: a cycle with two vertices joined to all of it, and two disjoint paths R and Q such that the ends of each are joined to all of the other. If both classes induce forests, a convexity argument gives at least (a − μ)(b − μ)/4 copies of the second kind, where a, b are the class sizes and μ is the number of missing cross pairs. This gives Theorem 2, with the equality case. For Theorem 1, supersaturation and stability give a partition with few inner edges. A bounded number of vertices can have many neighbours in their own class. Counting copies of the first kind bounds the inner edges and the degrees of these vertices. Then there are three cases. Either the forest count applies to the rest of the graph, or these vertices can be placed so that both classes induce forests, or there is exactly one such vertex and it gives more copies than needed. That there is only one uses a small lemma on set systems.

**How to check.** PROOF.md has the full proofs. `sh run_all.sh` takes about one minute (Python 3 and a C compiler). It checks the parts with finite content: both kinds of copies are triangulated spheres; the least number over all graphs with T(n) edges, 4 ≤ n ≤ 8; the example up to n = 16; Theorem 2, also in its form for unequal classes, for six graphs K_{a,b} with a + b ≤ 12, with all ways to add the edges; the two lemmas and one count on random instances. Nine controls must fail. logs/exhaustive.txt has a search over all graphs with n ≤ 10 (needs nauty): the least number is 1, 3, 1, 3, 3, 6, 6 for n = 4, …, 10. The asymptotic part of Theorem 1 is proved by hand only.

**What is not ours.** The answer to the question, the form of the subgraphs (K_4, or a cycle joined to two vertices) and the extremal graphs with T(n) − 1 edges are known. Supersaturation, stability and the removal lemma are standard. Mubayi (arXiv 0905.3146), Pikhurko and Yilma (arXiv 1208.4319) and Ma and Yuan (arXiv 2310.08081) count copies of one fixed graph F above its own Turán number. For every fixed saturated planar F with more than 3 vertices that number exceeds T(n) by an amount tending to infinity, so these theorems do not apply at T(n) edges for large n. Submission 8ulyx9 determines the threshold for 4 ≤ n ≤ 8 by computer and does not count copies.

**Status.** Theorems 1 and 2 are proved by hand; no human mathematician has checked them and they are not formalized. The proof gives no usable n_0. The exact value of f(n) for large n is open; we ask whether the graphs of the upper bound are optimal. We found no earlier count of these subgraphs, but we could not open Simonovits's thesis. Written with Claude Opus 5.6 in Claude Code at the request of Daniel Seijo.
