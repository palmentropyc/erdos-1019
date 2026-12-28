# Erdős 1019: the least number of saturated planar subgraphs with more than 3 vertices at the threshold is n²/16 + o(n²)

A planar graph with k vertices and 3k − 6 edges is called saturated. Erdős asked whether every graph with n vertices and T(n) = ⌊n²/4⌋ + ⌊(n+1)/2⌋ edges contains a saturated planar subgraph with more than 3 vertices. The answer is yes and is due to Simonovits (a proof was posted by S. Cambie in 2025). With T(n) − 1 edges there may be none. This note counts them.

*Copy* means a subgraph, not necessarily induced, that is a saturated planar graph with at least 4 vertices. N(G) is the number of copies in G.

- **Theorem 1.** Let f(n) be the least N(G) over all graphs with n vertices and at least T(n) edges. Then f(n) = n²/16 + o(n²). The upper bound is explicit: f(n) ≤ (n² + 6n + 5)/16 for every n ≥ 5.
- **Theorem 2.** If 4 | n, n ≥ 8, and G has at least T(n) edges and contains K_{n/2,n/2}, then N(G) ≥ n²/16, with equality only for K_{n/2,n/2} with a perfect matching inside each class.

So for large n one additional edge raises the least number from 0 to about n²/16. The proof of the lower bound uses supersaturation and stability theorems and gives no usable n_0. The exact value of f(n) for large n is open.

Files

- `PROOF.md`: statements, proofs, open questions, what follows from known results, sources. `body.md`: short text. `NOTES.md`: searches, submissions of others, doubts.
- `src/triangulations.py`: all saturated planar graphs with 4 to 10 vertices.
- `src/least.c`: counts copies; least number over all labelled graphs with n ≤ 8, over graphs in graph6 format, over K_{a,b} plus some edges; the example; Lemma 1 and the count of Case III, Step 4, on random graphs with one special vertex.
- `src/spheres.c`: a second counter that does not use the list of triangulations and has no limit on the size of the subgraphs; Theorem 2 for K_{a,b} with 8 ≤ a + b ≤ 12, all ways to add the edges; the example up to n = 16.
- `src/check_sets.py`: Lemma 2 of the proof (set systems) on random families.
- `src/check_copies.py`: the two kinds of copies used in the proof are triangulated spheres.
- `run_all.sh`: runs everything, with controls that must fail; Python 3 (standard library) and a C compiler; about one minute. `logs/run.log`: its output. `logs/exhaustive.txt`: the search over all graphs with n ≤ 10, which needs geng from nauty.

**Use of AI.** Claude Opus 5.6 in Claude Code wrote the proofs, the code and the text at the request of Daniel Seijo. No human mathematician has checked them. They are not formalized.
