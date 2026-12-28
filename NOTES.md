# Notes on 1019 (28 December 2026)

## State of the problem

The printed question (does every graph with n vertices and T(n) = ⌊n²/4⌋ + ⌊(n+1)/2⌋ edges contain a saturated planar subgraph with more than 3 vertices?) is answered: yes, Simonovits (announced by Erdős in 1971; the thesis is not published), in the form K_4 or C_l + 2K_1. S. Cambie posted a proof in the discussion of the problem in November 2025. Lean proofs exist in plby/lean-proofs, CollinYuanjieRen/awards and Jayyhk/erdos-lean. The graphs with T(n) − 1 edges and no such subgraph are known (a tree joined to an independent set). We claim nothing about this question.

## Three questions

1. *Which published theorem covers which case today?* For the number of copies at T(n) edges, only N(G) ≥ 1 (Simonovits), hence N(G) ≥ q + 1 with T(n) + q edges. Mubayi (arXiv 0905.3146), Pikhurko–Yilma (1208.4319) and Ma–Yuan (2310.08081) count copies of one fixed graph F in graphs with more than ex(n, F) edges. For every fixed saturated planar F with more than 3 vertices, ex(n, F) − T(n) → ∞ (proof in PROOF.md, Section 9), so their theorems do not apply at T(n) edges for large n. In particular a double wheel C_l + 2K_1 with even l has chromatic number 3 but is not colour-critical, and K_4 and the other colour-critical ones have chromatic number 4 and Turán number about n²/3. K_5 minus an edge has chromatic number 4.
2. *Does the statement follow from a known one in one line?* We know no such argument. The copies in the extremal examples have unbounded size when the inner forests have large components, so averaging over subgraphs of fixed size gives nothing at the threshold. Supersaturation needs a constant times n² edges more than n²/4.
3. *What exactly is new?* The least number of copies at T(n) edges is n²/16 + o(n²) (Theorem 1), and exactly n²/16, with one extremal graph, if 4 | n, n ≥ 8 and the graph contains K_{n/2,n/2} (Theorem 2).

## Submissions of others and the working report

ops list for 1019: one submission, 8ulyx9 (26 December 2026, VERIFIED; repository davidbp87-droid/erdos-1019-saturated-planar-extremal-n8). It proves by a finite computation that for n = 4, …, 8 the largest number of edges without a saturated planar subgraph is ⌊n²/4⌋ + ⌊(n−1)/2⌋ = T(n) − 1. It says nothing about the number of copies. So our Theorems 1 and 2 are not contained in it. Our own search over all graphs with n ≤ 10 gives the same threshold as a by-product; we do not claim it. The site has no report page for 1019.

## Searches

- DataCite (arXiv and Zenodo): saturated planar subgraphs; planar supersaturation; triangulations supersaturation; counting triangulations threshold; planar Turan counting; counting substructures color critical; supersaturation triangulation; triangulated spheres; Pikhurko Yilma; and six earlier queries. Nothing on the number of saturated planar subgraphs.
- DataCite records (Zenodo included) with the number 1019 in the title: the list has 17 titles, none about this problem.
- GitHub names: erdos 1019, erdos1019, saturated planar, planar supersaturation, simonovits planar, triangulation count, octahedron supersaturation, planar subgraph count. Only the repository of 8ulyx9.
- Searched last on 28 December 2026, 06:23.

A search cannot exclude that the order n² or the constant 1/16 is known to specialists, for example from Simonovits's thesis, which we could not open.

## How the proof was checked

- Read once from the first line after it was written, by the same AI that wrote it, with every constant recomputed. Changes: the choice of the small constant γ before (7) is now stated; earlier version of Section 9 had two wrong remarks on planar graphs, corrected.
- `run_all.sh` tests the parts that have finite content: the two kinds of copies; the threshold for 4 ≤ n ≤ 8; the number of copies in the example, n = 5, …, 16; Theorem 2 with all ways to add the edges for K_{4,4}, K_{5,4}, K_{5,5}, K_{6,5}, K_{6,6}, K_{7,5} (least numbers 4, 6, 8, 10, 9, 10), with the equality case; Lemma 1; Lemma 2; inequality (15) and the count of Case III, Step 4, for graphs with one special vertex and no missing pair. For K_{4,3} the condition a < 2b − 2 fails and there is another graph with exactly ab/4 copies; this is one of the controls. The first control written for Lemma 2 (dropping the disjointness condition) did not fail, so it tested nothing; it was replaced by a weaker right side, which fails.
- Not tested by computer: the reduction to a few special vertices, inequalities (4) to (13), the choice of ω, Cases I and II, and in Case III Step 1 apart from Lemma 2, Step 5, and everything with missing pairs. They are asymptotic and checked by hand only. Theorem 2 is tested for graphs with exactly T(n) edges. The search over all graphs with n = 9 and 10 (`logs/exhaustive.txt`) needs geng and is not repeated by `run_all.sh`.

## Doubts

- Case III, Step 1 (exactly one special vertex) is the most delicate step: it needs the bound for the special vertices with an error ω/10 that is smaller than their least inner degree ω. This is why ω is chosen by a pigeonhole argument, inequality (10).
- n_0 is not computed. For n ≤ 10 the least number is C(⌈n/2⌉ − 1, 2), attained by other graphs than the ones that give n²/16.
- Exact value for large n: open. The natural conjecture is the number of copies of the graphs in Section 2.

## What did not work

A first version proved only N(G) ≥ c n² with a constant that was not computed. It used vertices with inner degree above a fixed small multiple of n and lost the constant when there is such a vertex. The merging argument of Lemma 2 repaired this.

## Review before publication (28 December 2026)

A second reader (another AI agent, not a human) derived both theorems again, step by step, and found no mathematical error. That reader wrote another counter of saturated planar subgraphs, which fills discs triangle by triangle and has no limit on the number of vertices. It agreed with `src/least.c` on 320 random graphs with 6 to 10 vertices, and gave the least numbers for Theorem 2 with unequal classes. `src/spheres.c` contains that counter; the tests around it were written for this folder. The reader also ran simulated annealing at T(n) edges for n = 8, …, 16 and found the least numbers 3, 6, 6, 10, 9, 15, 15, 20, 16; for n ≤ 10 they agree with the search over all graphs, for larger n they are upper bounds only. The annealing program is not in this folder.

Changes made after the review:

- With the definition used here a triangle is also saturated. So "with more than 3 vertices" was missing in the title of README.md, in one sentence of body.md and in one of these notes, and those sentences were false as written. One sentence in Section 9 of PROOF.md was false for general colour-critical graphs, for example for C_5; it now speaks of saturated planar graphs only.
- These notes said that the counts of Case III, Steps 4 and 5, are tested. Only Step 4 is.
- Two controls were weak. "Theorem 2 with a larger bound" tested only the exit code; the bound is now tested for each graph. The control for one special vertex used another formula than the test; it is replaced by two controls, for (15) with one edge less and for the count of Step 4 with the weaker condition x_A ≥ 1.

Not opened by us or by the reader: Simonovits's thesis, Erdős's papers of 1969 and 1971 (known to us through the summaries in plasma-ai/erdos), the proof posted by Cambie, and the papers of Pikhurko–Yilma and Ma–Yuan beyond their abstracts and introductions. The Lean proofs were not built.
