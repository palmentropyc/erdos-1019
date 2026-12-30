# Erdős 1019: at the threshold there are at least (1/16 − o(1)) n² saturated planar subgraphs with more than 3 vertices

## 0. Statements

A planar graph with k ≥ 3 vertices and 3k − 6 edges is called *saturated*; it is a triangulation of the sphere. Put

 T(n) = ⌊n²/4⌋ + ⌊(n+1)/2⌋ = ⌊(n+1)²/4⌋.

Erdős asked whether every graph with n vertices and T(n) edges contains a saturated planar subgraph with more than 3 vertices. The answer is yes. It is due to Simonovits (announced by Erdős in 1971; a proof was posted by S. Cambie in 2025), in the stronger form that there is a K_4 or a graph C_l + 2K_1 (a cycle and two further vertices joined to all of it). With T(n) − 1 edges there need not be one.

In this note *copy* means: a subgraph of G, not necessarily induced, that is a saturated planar graph with at least 4 vertices. Two copies are different if they are different subgraphs (sets of vertices and edges). N(G) is the number of copies in G. All graphs are finite and simple. So the known theorem says N(G) ≥ 1 if e(G) ≥ T(n), n ≥ 4.

Let f(n) be the least N(G) over all graphs G with n vertices and at least T(n) edges.

**Theorem 1.** f(n) = n²/16 + o(n²). More precisely, f(n) ≤ (n² + 6n + 5)/16 for every n ≥ 5, and for every κ > 0 there is n_0 such that f(n) ≥ (1/16 − κ) n² for n ≥ n_0. In particular there is c > 0 with f(n) ≥ c n² for all n ≥ 4.

So between T(n) − 1 and T(n) edges the least number of copies jumps from 0 to about n²/16.

**Theorem 2.** Let b ≤ a < 2b − 2 and n = a + b. Let G be a graph with n vertices and at least T(n) edges that contains a complete bipartite graph K_{a,b}. Then N(G) ≥ ab/4. Equality holds if and only if a = b, a is even, and G consists of K_{a,a} and a perfect matching inside each of its two classes.

In particular, if 4 | n, n ≥ 8, the least number of copies in a graph with n vertices and at least T(n) edges that contains K_{n/2,n/2} is exactly n²/16, with one extremal graph.

The proof of the lower bound in Theorem 1 uses supersaturation and stability theorems, so it gives no usable n_0. We do not know the exact value of f(n) for large n (Section 8).

## 1. Two kinds of copies, and how copies are told apart

**Kind 1.** Z is a cycle in G and s, s' are two vertices outside Z, both adjacent to every vertex of Z. Then Z, s, s' and the 2|Z| edges between them form a copy: |Z| + 2 vertices and 3|Z| edges, drawn with s inside and s' outside Z.

**Kind 2.** R = r_1 … r_i and Q = s_1 … s_j are disjoint paths in G, i, j ≥ 2, such that r_1 and r_i are adjacent to all vertices of Q, and s_1 and s_j are adjacent to all vertices of R. Then the edges of R and Q together with the edges from r_1 and r_i to Q and from s_1 and s_j to R form a copy. It has i + j vertices and (i−1) + (j−1) + 2j + 2i − 4 = 3(i+j) − 6 edges (four edges are counted twice). Drawing: take the 4-cycle r_1 s_1 r_i s_j. Draw R inside, from r_1 to r_i, with its vertices joined to s_1 and s_j on its two sides. Draw Q outside, from s_1 to s_j, with its vertices joined to r_1 and r_i. Vertices of R and Q that are not end vertices need not be adjacent to each other. For i = j = 2 it is a K_4.

If V(G) = A ∪ B is a partition, the edges inside A and inside B are called *inner* edges, the others *cross* edges. A pair in A × B that is not an edge is a *missing pair*.

**The example with T(n) − 1 edges (known).** Let B be independent, G[A] a tree and all cross pairs present. Then N(G) = 0: every triangle has two vertices in A, so a copy with k vertices has 2k − 4 faces with at least one inner edge each; an edge is in two faces, so there are at least k − 2 inner edges; these form a forest in A, so the copy has at least k − 1 vertices in A and at most one in B. Then it has at most (k−2) + (k−1) < 3k − 6 edges if k ≥ 4, a contradiction. With |A| = ⌈n/2⌉ the graph has T(n) − 1 edges.

## 2. The example with about n²/16 copies

Let |A| = ⌈n/2⌉, |B| = ⌊n/2⌋, take all cross edges, and inside A and B vertex-disjoint edges, T(n) − |A||B| of them; if there are not enough disjoint edges, one component is a path with 3 vertices. In detail, with s = ⌊n/4⌋:

| n | components inside A | components inside B | P_A | P_B |
|---|---|---|---|---|
| 4s | s edges | s edges | s | s |
| 4s+1 | s−1 edges and a path with 3 vertices | s edges | s+2 | s |
| 4s+2 | s−1 edges and a path with 3 vertices | s edges and a single vertex | s+2 | s |
| 4s+3 | s+1 edges | s−1 edges and a path with 3 vertices | s+1 | s+2 |

Here P_A, P_B are the numbers of paths with at least 2 vertices in G[A], G[B]. The number of edges is T(n) in each case.

**Claim.** N(G) = P_A · P_B, which is s², s(s+2), s(s+2), (s+1)(s+2). In all cases this is at most (n² + 6n + 5)/16.

Proof. G[A] and G[B] are forests, so each triangle has exactly one inner edge. A copy with k vertices has 2k − 4 faces, and each edge is in two faces, so it has exactly k − 2 inner edges. They form a forest on the k vertices with exactly 2 components. The copy has vertices in A and in B (a forest contains no copy), so its part in A is a tree T_A and its part in B is a tree T_B. A copy with only one vertex in B would have at most (k−2) + (k−1) edges, which is too few; so both trees have at least 2 vertices, and they lie inside components of G[A], G[B], so they are paths. One of the two forests G[A], G[B] has only components with at most 2 vertices, say G[B]. Then T_B is an edge s_1 s_2, the copy has 3k − 6 − (k − 2) = 2(k − 2) cross edges, and these are all pairs between T_A and T_B. So the copy is determined by T_A and T_B, and each choice gives a copy of kind 2. ∎

## 3. The forest lemma and Theorem 2

**Lemma 1.** Let G be a graph with n vertices and at least T(n) edges, V(G) = A ∪ B a partition with |A| = a, |B| = b, and suppose that G[A] and G[B] are forests. Let μ be the number of missing pairs and μ < min(a, b). Then

 N(G) ≥ (a − μ)(b − μ)/4.

Proof. Let p, q be the numbers of components of G[A], G[B]. Then T(n) ≤ e(G) = ab − μ + (a − p) + (b − q). As T(n) = ⌊(n+1)²/4⌋ is at least a(b+1) and at least b(a+1), we get

 p + q + μ ≤ b and p + q + μ ≤ a. (1)

Let A° be the set of vertices of A that are in no missing pair, a° = |A°| ≥ a − μ, and B°, b° in the same way. By (1), a° − p ≥ q ≥ 1 and b° − q ≥ p ≥ 1. The number P of pairs of vertices of A° that lie in the same component of G[A] is Σ C(c_i, 2), where c_1, …, c_p ≥ 0 are the numbers of vertices of A° in the components and Σ c_i = a°. By convexity

 P ≥ p · (a°/p)(a°/p − 1)/2 = a°(a° − p)/(2p) ≥ a° q/(2p). (2)

In the same way the number P' of pairs of vertices of B° in the same component of G[B] is at least b°(b° − q)/(2q) ≥ b° p/(2q). Take one pair of each sort, let R be the path in G[A] between the first two vertices and Q the path in G[B] between the other two. The ends of R are adjacent to all of B and the ends of Q to all of A. So R and Q give a copy of kind 2. Its inner edges are those of R and Q, so different choices give different copies. Hence N(G) ≥ P P' ≥ a° b°/4. ∎

**Proof of Theorem 2.** Let A, B be the classes of K_{a,b}; μ = 0.

*G[A] contains a cycle Z.* Every two vertices of B give with Z a copy of kind 1, and different pairs give different copies, since the copy meets B exactly in the pair. So N(G) ≥ b(b−1)/2 > ab/4, because a < 2b − 2. *G[B] contains a cycle.* Then N(G) ≥ a(a−1)/2 > ab/4, because 2(a − 1) ≥ 2(b − 1) > a ≥ b.

*Both are forests.* Lemma 1 gives N(G) ≥ ab/4.

*Equality.* Suppose N(G) = ab/4. Then both are forests, and equality holds everywhere in the proof of Lemma 1 (with a° = a, b° = b): a − p = q, b − q = p, and equality in the convexity inequalities. The first two give a = b = p + q. The function t(t−1)/2 is strictly convex, so all components of G[A] have the same number σ = a/p of vertices and all components of G[B] the same number τ = a/q. So 1/σ + 1/τ = (p + q)/a = 1 with integers σ, τ ≥ 1, and the only solution is σ = τ = 2. So a is even and both forests are perfect matchings. Then G has a² + a = T(2a) edges. Conversely, for this graph N(G) = (a/2)² by Section 2. ∎

## 4. Proof of Theorem 1: preparation

The upper bound is Section 2. Let 0 < κ_0 < 1/10. We show N(G) ≥ (1/16 − κ_0) n² for all graphs G with n vertices, e(G) ≥ T(n) and n large. (The last sentence of Theorem 1 follows: for small n use N(G) ≥ 1.)

**Constants.** Put

 λ = min(1/2000, κ_0/20), ζ = λ²/2, κ_1 = ζκ_0/2, h = ⌈40/(ζκ_0)⌉, τ = κ_1/200.

Further constants ω_1 > ω_2 > … > ω_{J+1} with J = ⌈3/τ⌉ are chosen one after the other, each small enough in terms of the earlier ones. The conditions are ω_1 ≤ min(ζ², κ_1², h^{−2})/10⁵ and, with K(ω) = ⌈10/ω²⌉ and ρ(ω) = 2^{−K(ω)} ω²/(100 K(ω)), ω_{i+1} ≤ τ ω_i ρ(ω_i)/100. After that ε, δ > 0 are chosen small in terms of all these, and n is large in terms of everything. θ denotes positive quantities, not always the same, that can be made smaller than any given positive function of the other constants by choosing ε, δ small enough and then n large enough. In particular O(1)/n ≤ θ.

*Known tools.* (T1) Supersaturation (Erdős and Simonovits): for every η > 0 there is ρ > 0 such that a graph with n ≥ n_1(η) vertices and at least (1/4 + η)n² edges contains at least ρ n⁶ copies of the octahedron K_{2,2,2}. (T2) Stability: for every δ > 0 there is ρ > 0 such that a graph with n ≥ n_2(δ) vertices, at least n²/4 edges and at most ρ n⁶ octahedra can be made bipartite by deleting at most δn² edges. (This follows from the graph removal lemma and the Erdős–Simonovits stability theorem.) An octahedron is a copy of kind 1.

**Minimum degree.** Let σ > 0 be small, and delete vertices one after another as long as the current graph, with n_i vertices, has a vertex of degree less than (1/2 − ε)n_i, but at most ⌈σn⌉ of them. Since T(n_i) − T(n_i − 1) = ⌈n_i/2⌉, each deletion increases e − T by at least εn_i ≥ εn/2. If ⌈σn⌉ vertices were deleted, the last graph would have n' vertices and at least n'²/4 + σεn²/2 edges, and by (T1) at least a constant times n⁶ copies. Otherwise the process stops earlier with a graph G' with n' ≥ (1 − σ)n − 1 vertices, e(G') ≥ T(n'), minimum degree at least (1/2 − ε)n', and N(G) ≥ N(G'). As σ is arbitrary, it is enough to consider graphs with minimum degree at least (1/2 − ε)n.

**From now on** G has n vertices, e(G) ≥ T(n), minimum degree at least (1/2 − ε)n. Put m = n/2 and suppose

 N(G) ≤ (1/4 − κ_0) m². (3)

We derive a contradiction. (Since m² = n²/4, this gives N(G) ≥ (1/16 − κ_0/4) n² and proves the claim.)

**Partition.** By (3) and (T2) there is a partition with at most δn² inner edges. We take a partition V(G) = A ∪ B with the least number of inner edges. Then every vertex has at least as many neighbours on the other side as on its own side. From e(G) ≥ n²/4 and |A||B| = n²/4 − (|A| − n/2)² we get |A|, |B| = (1 ± θ)m, and there are at most δn² missing pairs. A vertex v with d inner neighbours is in at most d + θm missing pairs, by the minimum degree.

**Special vertices.** Let ω be one of ω_1, …, ω_{J+1}, K = K(ω), and let W be the set of vertices with at least ωm inner neighbours.

*|W| < K.* Every v ∈ W has at least ωm neighbours in A and at least ωm in B. Suppose |W| ≥ K and take K vertices of W. For (r, s) ∈ A × B let t(r,s) be the number of the K vertices adjacent to both. The mean of t is at least Kω²m²/(1.1m²) > 9, so by convexity Σ C(t(r,s), 2) ≥ 36 |A||B| ≥ 30m². So two of the K vertices, v and v', have common neighbourhoods A' ⊂ A and B' ⊂ B with |A'||B'| ≥ 30m²/C(K,2) ≥ 60m²/K². We use the following remark, also later.

(R) *If v ≠ v' have common neighbours A' ⊂ A, B' ⊂ B with |A'||B'| ≥ γm², where γ > 0 is a fixed function of the constants, there is a contradiction to (3).* Both sets have at least γm/2 elements. Between A' and B' there are C(|A'|,2)·C(|B'|,2) ≥ (|A'||B'|)²/5 possible 4-cycles, and at most 4δm²|A'||B'| of them contain a missing pair. For δ small, at least a constant times m⁴ of these 4-cycles are in G. Each of them with v, v' is a copy of kind 1.

Let W = {w_1, …, w_k}, k < K, A_0 = A∖W, B_0 = B∖W, a_0 = |A_0|, b_0 = |B_0|, both (1 ± θ)m. Let P_i ⊂ A_0 and Q_i ⊂ B_0 be the sets of neighbours of w_i in A_0 and B_0. Let x_0 = e(G[A_0]), y_0 = e(G[B_0]) and μ_0 the number of missing pairs in A_0 × B_0. For u ∈ A_0 let d(u) < ωm be its degree in G[A_0], and for s ∈ B_0 let M_s ⊂ A_0 be the set of vertices of A_0 not adjacent to s. Each vertex of A_0 ∪ B_0 is in fewer than 2ωm missing pairs. We use the scaled numbers

 ξ = x_0/m, η = y_0/m, ν = μ_0/m, α_i = |P_i|/m, β_i = |Q_i|/m, e_i = α_i + β_i − 1.

Here α_i, β_i ≤ 1 + θ and α_i, β_i ≥ ω − θ, and e_i ≥ −θ by the minimum degree. The *cyclomatic number* of a graph is (edges) − (vertices) + (components). A graph with cyclomatic number z has at least z different cycles. If a vertex of degree d is deleted, the cyclomatic number decreases by at most d and the number of components increases by at most d.

**Inequality (4).** For X ⊂ A_0 the cyclomatic number of G[X] is at most 3ωμ_0 + 1. The same holds for subsets of B_0. In particular x_0 ≤ a_0 + 3ωμ_0, and G[A_0] has at most a_0 − x_0 + 3ωμ_0 + 1 components.

Proof. Let z be the cyclomatic number and g(s) = Σ_{u ∈ M_s} d(u) for s ∈ B_0. If s, s' ∈ B_0, then G[X∖(M_s ∪ M_{s'})] has at least z − g(s) − g(s') cycles. Each of them gives with s, s' a copy of kind 1 that meets B_0 exactly in {s, s'}. So the sum of z − g(s) − g(s') over all pairs is at most N(G) ≤ m²/4. Now Σ_s g(s) = Σ_u d(u)·(number of missing pairs of u in A_0 × B_0) ≤ ωmμ_0. So

 C(b_0, 2) z ≤ (b_0 − 1) ωm μ_0 + m²/4,

and z ≤ (2 + θ)ωμ_0 + 1/2 + θ. ∎

**Counting edges.** e(G) = a_0b_0 − μ_0 + x_0 + y_0 + Σ_i(|P_i| + |Q_i|) + e(G[W]). As a_0b_0 ≤ (n − k)²/4 and T(n) ≥ (n² + 2n)/4, we have T(n) − a_0b_0 ≥ m(k+1) − k²/4. Hence

 x_0 + y_0 + Σ_i (|P_i| + |Q_i| − m) ≥ μ_0 + m − K², so ξ + η + Σ_i e_i ≥ 1 + ν − θ. (5)

With (4) this gives first μ_0 ≤ 3(K+1)m, so ν, ξ, η are bounded by a constant that depends only on ω.

**Inequality (6).** Let V ⊂ {1, …, k} and let B' ⊂ ∩_{i∈V} Q_i (B' ⊂ B_0 if V is empty) have b' ≥ 2 elements. Then

 b'(x_0 + Σ_{i∈V} |P_i| − a_0) ≤ 2 Σ_{u∈A_0} d(u)·μ(u, B') + (θm²)(1 + m/b'),

where μ(u, B') is the number of vertices of B' not adjacent to u.

Proof. Let J be the graph with vertex set A_0 ∪ {w_i : i ∈ V}, the edges of G[A_0] and the edges from w_i to P_i, i ∈ V. It has x_0 + Σ_V|P_i| edges and at most a_0 + k vertices. All s ∈ B' are adjacent to all w_i, i ∈ V. In J the degree of u ∈ A_0 is at most d(u) + k. As in the proof of (4), for s, s' ∈ B' the graph J − (M_s ∪ M_{s'}) has at least Δ − g'(s) − g'(s') cycles, with Δ = x_0 + Σ_V|P_i| − a_0 − k and g'(s) = Σ_{u∈M_s}(d(u) + k), and each gives a copy of kind 1 that meets B_0 exactly in {s, s'}. Summing over the pairs in B', C(b', 2)Δ ≤ (b' − 1)Σ_{s∈B'} g'(s) + m²/4, so b'Δ ≤ 2Σ_{s∈B'}g'(s) + m²/(2(b' − 1)). Here Σ_{s∈B'} g'(s) ≤ Σ_u d(u)μ(u, B') + Kμ_0. The terms Kμ_0, kb' and m²/b' ≤ θm²·(m/b') are absorbed in the last term. ∎

For U ⊂ {1, …, k} let B_U be the set of s ∈ B_0 with {i : s ∈ Q_i} = U. These at most 2^K *classes* partition B_0. Let 𝒰 be a set of subsets. Apply (6) to V = U, B' = B_U for all U ∈ 𝒰 with |B_U| ≥ γm, where γ > 0 is a constant that we may fix as small as we like before ε, δ and n. The classes with |B_U| < γm contribute at most 2^K γm times C m, where C depends only on ω. This is 2^K γC m², which is not a θ-term in the strict sense, because it does not tend to 0 with ε, δ and 1/n; but γ is chosen after ω and K, and so small that 2^K γC is as small as we need. In this sense we write θm² for it below. As d(u) < ωm and the classes are disjoint, we get

 Σ_{U ∈ 𝒰} |B_U| ( x_0 + Σ_{i ∈ U} |P_i| − a_0 ) ≤ 2ωm μ_0 + θm². (7)

If 𝒰 contains all subsets, Σ_U |B_U| Σ_{i∈U}|P_i| = Σ_i |P_i||Q_i|, and after division by m²

 Σ_i α_iβ_i ≤ 1 − ξ + 2ων + θ, and by symmetry Σ_i α_iβ_i ≤ 1 − η + 2ων + θ. (8)

Since e_i = α_iβ_i − (1 − α_i)(1 − β_i), (5) and (8) give

 ν + Σ_i (1 − α_i)(1 − β_i) ≤ min(ξ, η) + 2ων + θ. (9)

Each product in (9) is at least −θ. By (4), ξ ≤ 1 + 3ων + θ. So ν(1 − 5ω) ≤ 1 + θ and ν ≤ 1.1.

**Choice of ω.** All this holds for each ω_i. For the smallest one, ω_{J+1}, consider the vertices of W. If v = w_i ∈ A, its number of inner neighbours is α_im up to θm, α_i ≤ β_i + θ and α_i + β_i ≥ 1 − θ, so β_i ≥ 0.49 and α_i ≤ 2.05α_iβ_i; similarly for v ∈ B. By (8) the sum of the numbers of inner neighbours over all vertices with at least ω_{J+1}m inner neighbours is at most 2.4m. So there is an i ≤ J such that the vertices whose number of inner neighbours is between ω_{i+1}m and ω_im have together at most 2.4m/J ≤ τm inner neighbours. **We fix ω = ω_i and ω' = ω_{i+1} for such an i**, and W, A_0, B_0, … refer to this ω. The vertices of A_0 ∪ B_0 with at least ω'm inner neighbours are called *middle* vertices. So

 Σ_{u middle} d(u) ≤ τm, and ω' ≤ τωρ/100 with ρ = ρ(ω) = 2^{−K}ω²/(100K). (10)

We distinguish three cases: (I) ξ, η ≥ ζ and ξ + η ≥ 1 − κ_1; (II) min(ξ, η) < ζ; (III) ξ, η ≥ ζ and ξ + η < 1 − κ_1.

## 5. Case I: ξ, η ≥ ζ and ξ + η ≥ 1 − κ_1

This is the case of the example of Section 2. We count copies of kind 2 with R ⊂ A_0, Q ⊂ B_0.

*The paths Q.* Let F be a spanning forest of G[B_0] with the same components. By (4) it has at most (1 − η + 4ω + θ)m components. Root its trees. For some residue r modulo h at most b_0/h edges of F join a vertex of level j to one of level j + 1 with j ≡ r (mod h). Delete them. The pieces have depth at most h − 1, so two vertices of a piece are joined by a path of F with at most 2h − 1 vertices. The number of pieces is q' ≤ (1 − η + 2/h)m. Let g(s) = Σ_{u∈M_s} d(u). Σ_s g(s) ≤ ωmμ_0 ≤ 1.1ωm², so all but at most 1.1√ω m vertices s ∈ B_0 satisfy g(s) ≤ √ω m; call these good. There are b° ≥ (1 − 2√ω)m good vertices. By convexity, as in (2), the number of pairs of good vertices in the same piece is at least

 b°(b° − q')/(2q') ≥ (m/2)(η − 3/h)/(1 − η + 2/h).

*The paths R.* Fix such a pair s, s' and let Q be the path of F between them. Let X = A_0∖(M_s ∪ M_{s'}), and let A_Q ⊂ X be the set of vertices of A_0 adjacent to all vertices of Q. |A_Q| ≥ a_0 − 2h·2ωm. By (4), G[X] has at most a_0 − x_0 + 3ωμ_0 + 1 + g(s) + g(s') ≤ (1 − ξ + 1/h)m components. So, as before, at least

 (m/2)(ξ − 2/h)/(1 − ξ + 1/h)

pairs r, r' ∈ A_Q are in the same component of G[X]. Choose for each such pair a path R in G[X] between them. r and r' are adjacent to all of Q, and s and s' are adjacent to all of X. So R and Q give a copy of kind 2. Its edges inside A_0 and B_0 are those of R and Q, so different choices of the two pairs give different copies.

*Conclusion.* 1 − η ≤ ξ + κ_1 and 1 − ξ ≤ η + κ_1. So

 N(G) ≥ (m²/4) · (ξ − 2/h)/(ξ + κ_1 + 2/h) · (η − 3/h)/(η + κ_1 + 1/h) ≥ (m²/4)(1 − 2(κ_1 + 5/h)/ζ) ≥ (m²/4)(1 − 5κ_0/4) > (1/4 − κ_0)m²,

since κ_1/ζ = κ_0/2 and 5/(hζ) ≤ κ_0/8. This contradicts (3).

## 6. Case II: min(ξ, η) < ζ

By symmetry let η < ζ. (9) gives ν ≤ 1.1ζ and (1 − α_i)(1 − β_i) ≤ 1.1ζ < λ² for every i. So for every i, α_i ≥ 1 − λ or β_i ≥ 1 − λ. Let W_1 = {i : β_i ≥ 1 − λ} and let W_2 be the set of the other i; for these α_i ≥ 1 − λ.

**Step 1.** Put A* = A_0 ∪ {w_i : i ∈ W_1}, B* = B_0 ∪ {w_i : i ∈ W_2}. One of the two sets A*, B*, call it S and the other one L, has the following properties:

(i) |L|, |S| = (1 ± θ)m, e(G[S]) ≤ 6λm;
(ii) at most 22 vertices of L (*hubs*) have degree at least m/10 in G[L], and each hub is adjacent to all but at most 1.1λm vertices of S.

Proof. Let Y = ∪_{i∈W_2} Q_i. Apply (7) to the set of all U that contain an element of W_2; the union of these classes is Y. As ν ≤ 1.1ζ and ω ≤ ζ²/10⁵, the right side is at most ζ²m², so

 |Y|(x_0 − a_0) + Σ_{i∈W_2} |P_i||Q_i| + Σ_{j∈W_1} |P_j||Q_j ∩ Y| ≤ ζ²m². (11)

For i ∈ W_2 we have |P_i| ≥ (1 − λ)m.

*Case |Y| ≥ 4λm.* Σ_{i∈W_2}|Q_i| ≥ |Y|. For j ∈ W_1, |Q_j ∩ Y| ≥ |Y| − (b_0 − |Q_j|) ≥ |Y| − (λ + θ)m ≥ |Y|/2. Divide (11) by |Y|: x_0 + ½Σ_{j∈W_1}|P_j| ≤ a_0 − (1 − λ)m + ζ²m/(4λ) ≤ 1.1λm. So e(G[A*]) ≤ x_0 + Σ_{j∈W_1}|P_j| + K² ≤ 3λm. Take S = A*, L = B*.

*Case |Y| < 4λm.* By (11), (1 − λ)m Σ_{i∈W_2}|Q_i| ≤ ζ²m² + |Y|a_0, so Σ_{i∈W_2}|Q_i| ≤ 4.1λm and e(G[B*]) ≤ y_0 + 4.1λm + K² ≤ 6λm. Take S = B*, L = A*.

(ii) in the case S = B*: vertices of A_0 have degree at most ωm + K < m/10 in G[L], so hubs are among the w_j, j ∈ W_1, and each of these is adjacent to all but at most b_0 − (1 − λ)m + K ≤ 1.1λm vertices of B*. By (8), ξ + Σ_{j∈W_1} α_jβ_j ≤ 1 + θ + 2ων, and β_j ≥ 1 − λ, so e(G[L]) ≤ x_0 + Σ_{j∈W_1}|P_j| + K² ≤ 1.1m. So there are at most 2 · 1.1m/(m/10) = 22 hubs. In the case S = A* the same argument holds with the second inequality in (8) and α_i ≥ 1 − λ for i ∈ W_2. ∎

Let l = |L|, s_0 = |S|, x = e(G[L]), y = e(G[S]) ≤ 6λm, and let μ be the number of missing pairs in L × S. Then x + y − μ = e(G) − l s_0 ≥ T(n) − l s_0, and T(n) ≥ l(s_0 + 1). So

 x + y ≥ l + μ. (12)

**Step 2.** μ ≤ 8λm.

Proof. Let S' be the set of vertices of S that are adjacent to all hubs. |S'| ≥ s_0 − 22 · 1.1λm ≥ 0.98m. For t ∈ S' let M_t be the set of vertices of L not adjacent to t and g(t) = Σ_{u∈M_t} d_L(u), where d_L is the degree in G[L]. M_t contains no hub, so each u in it has d_L(u) < m/10, and Σ_{t∈S'} g(t) ≤ (m/10)μ. For t, t' ∈ S' the graph G[L∖(M_t ∪ M_{t'})] has at least x − l − g(t) − g(t') cycles, and each gives a copy of kind 1 that meets S exactly in {t, t'}. Summing over all pairs and using x − l ≥ μ − y, C(|S'|, 2)(μ − y) ≤ (|S'| − 1)(m/10)μ + m²/4. So μ − y ≤ 0.21μ + 1 and μ ≤ 1.27(y + 1) ≤ 8λm. ∎

**Step 3.** G[L] and G[S] are forests: if Z is a cycle in G[L], all but at most μ ≤ 8λm vertices of S are adjacent to all of Z. Every two of them give with Z a copy of kind 1, so N(G) ≥ C(⌈0.9m⌉, 2) > m²/4. This contradicts (3). The same holds for a cycle in G[S].

**Step 4.** By Lemma 1 for the partition L ∪ S, N(G) ≥ (l − μ)(s_0 − μ)/4 ≥ (1 − 9λ)²m²/4 ≥ (1/4 − 5λ)m² > (1/4 − κ_0)m². This contradicts (3).

## 7. Case III: ξ, η ≥ ζ and ξ + η < 1 − κ_1

Put D = 1 − ξ − η > κ_1. By (5), Σ_i e_i ≥ D + ν − θ. We show first that there is exactly one special vertex.

**Consequences of (6).** Let V ⊂ {1, …, k} and B' ⊂ ∩_{i∈V}Q_i, |B'| = β'm with β' ≥ ρ. In (6) the vertices u that are not middle contribute at most 2ω'm·μ_0 ≤ 2.2ω'm². For a middle vertex, μ(u, B') ≤ min(2ωm, β'm). With (10) we get after division by β'm²

 Σ_{i∈V} α_i ≤ 1 − ξ + 3ω'/β' + min(2τ, 4ωτ/β') + θ. (13)

As ω' ≤ τρ/100, the right side is always at most 1 − ξ + 3τ. If β' ≥ κ_1/3, it is at most 1 − ξ + ω/10, because 12ωτ/κ_1 = 0.06ω and 9ω'/κ_1 ≤ ω/100. The same holds with the roles of the P_i, ξ and the Q_i, η exchanged.

**Lemma 2.** Let g ≥ 2, let A_1, B_1 be finite sets with at most (1 + θ)m elements and P_i ⊂ A_1, Q_i ⊂ B_1 (i = 1, …, g) sets with |P_i| + |Q_i| > (1 + θ)m. Suppose that

(a) for i ≠ j, P_i ∩ P_j = ∅ or Q_i ∩ Q_j = ∅;
(b) Σ_{i: s∈Q_i} |P_i| ≤ πm for every s ∈ B_1, and Σ_{i: r∈P_i} |Q_i| ≤ χm for every r ∈ A_1.

Then Σ_i (|P_i| + |Q_i| − (1 + θ)m) ≤ (π + χ + max(π, χ) − 2 − 2θ)m.

Proof. Induction on g. For any two indices i, j, |P_i| + |P_j| + |Q_i| + |Q_j| > 2(1 + θ)m, so P_i ∩ P_j ≠ ∅ or Q_i ∩ Q_j ≠ ∅, and by (a) exactly one of these holds. All P_i and Q_i are non-empty, so |P_i| ≤ πm and |Q_i| ≤ χm by (b).

g = 2: if Q_1 ∩ Q_2 ≠ ∅, then |P_1| + |P_2| ≤ πm by (b), and |Q_1| + |Q_2| ≤ 2χm. If P_1 ∩ P_2 ≠ ∅, exchange the roles.

g ≥ 3: by symmetry let Q_1 ∩ Q_2 ≠ ∅ and P_1 ∩ P_2 = ∅. Replace the two pairs (P_1, Q_1), (P_2, Q_2) by the one pair P = P_1 ∪ P_2, Q = Q_1 ∩ Q_2. As |Q_1 ∪ Q_2| ≤ (1 + θ)m, we have |P| + |Q| − (1 + θ)m ≥ Σ_{i=1,2}(|P_i| + |Q_i| − (1 + θ)m) > 0. So the left side of the claim does not decrease. (a) stays true: if P ∩ P_j ≠ ∅, say P_1 ∩ P_j ≠ ∅, then Q_1 ∩ Q_j = ∅ and Q ∩ Q_j = ∅. (b) stays true: for s ∈ Q the first sum is unchanged and for the other s it does not increase; each r ∈ P is in exactly one of P_1, P_2, and |Q| ≤ |Q_1|, |Q_2|. ∎

**Step 1. k = 1.** Let I be the set of the i with e_i > ω²/K. The other i contribute at most ω² to Σe_i.

*|I| = 0* is impossible, since D > κ_1 > ω² + θ.

*|I| ≥ 2 is impossible.* We change the sets P_i, Q_i, i ∈ I, slightly so that Lemma 2 applies with A_1 = A_0, B_1 = B_0. First, delete from all Q_i the classes B_U with |B_U| < ρm. By (13) with V = U, B' = B_U, for the remaining s the sum Σ_{i: s∈Q_i} α_i is at most 1 − ξ + 3τ. Do the same with the P_i. This changes each |P_i|, |Q_i| by at most 2^Kρm = ω²m/(100K). Next, by (R), |P_i ∩ P_j||Q_i ∩ Q_j| ≤ θm² for i ≠ j. So one of the two intersections has at most θm elements; delete it from P_i or Q_i. All sums in (b) only decrease. Now (a) holds, (b) holds with π = 1 − ξ + 3τ, χ = 1 − η + 3τ, and |P_i| + |Q_i| > (1 + θ)m still holds for i ∈ I. Lemma 2 gives, for the original e_i,

 Σ_{i∈I} e_i ≤ π + χ + max(π, χ) − 2 + ω² + θ ≤ 1 − ξ − η − min(ξ, η) + 9τ + ω² + θ ≤ D − ζ + 9τ + ω² + θ.

As 9τ < ζ/10, this contradicts Σ_{i∈I} e_i ≥ D − ω² − θ.

*So I has one element, say I = {1}, and e_1 ≥ D + ν − ω² − θ.* Since α_1, β_1 ≤ 1 + θ, both are at least D − ω² − θ ≥ κ_1/2. By (13) with V = {1}, B' = Q_1 and the symmetric statement,

 α_1 ≤ 1 − ξ + ω/10, β_1 ≤ 1 − η + ω/10. (14)

Suppose k ≥ 2. e_2 ≥ −θ, so |P_1 ∩ P_2| + |Q_1 ∩ Q_2| ≥ |P_1| + |P_2| + |Q_1| + |Q_2| − a_0 − b_0 ≥ (D − ω² − θ)m, and one of the two intersections, say Q_1 ∩ Q_2, has at least κ_1m/3 elements. By (13) with V = {1, 2}, B' = Q_1 ∩ Q_2, α_1 + α_2 ≤ 1 − ξ + ω/10. As α_2 ≥ ω − θ, α_1 ≤ 1 − ξ − 0.9ω + θ. With (14), e_1 ≤ D − 0.8ω + θ, a contradiction to e_1 ≥ D − ω² − θ. If P_1 ∩ P_2 is the large one, exchange the roles. So k = 1. ∎

Write w = w_1, P = P_1, Q = Q_1. |P|, |Q| ≥ κ_1m/2. (5) with k = 1 and (14) give ν ≤ ω/5 + θ, so μ_0 ≤ ωm/4.

**Step 2.** G[A_0] and G[B_0] are forests. A cycle in G[A_0] is contained in the common neighbourhood of all but at most μ_0 vertices of B_0, which gives at least C(⌈0.9m⌉, 2) > m²/4 copies of kind 1. The same holds for B_0.

Let p and q be the numbers of their components. As n = a_0 + b_0 + 1, T(n) ≥ (a_0 + 1)(b_0 + 1), and e(G) = a_0b_0 − μ_0 + (a_0 − p) + (b_0 − q) + |P| + |Q|. So |P| + |Q| ≥ p + q + μ_0 + 1. Let j_A be the number of components of G[A_0] that contain no element of P, and x_A = |P| − (p − j_A) ≥ 0; j_B and x_B in the same way for B_0 and Q. Then

 x_A + x_B ≥ j_A + j_B + μ_0 + 1. (15)

**Step 3.** x_A, x_B ≤ J_0 := 6/κ_1². From each component of G[A_0] that contains c ≥ 2 elements of P choose c − 1 pairs of them. Together these are x_A pairs. For such a pair r, r' let R be the path in G[A_0] between them. R and w form a cycle. All but at most μ_0 vertices of Q are adjacent to all of R, and all are adjacent to w. So there are at least C(⌈κ_1m/3⌉, 2) ≥ κ_1²m²/20 copies of kind 1 for each of the x_A cycles, and different cycles give different copies. By (3), x_A ≤ 5/κ_1². The same holds for x_B.

By (15), μ_0, j_A, j_B ≤ 2J_0. Call a vertex of A_0 ∪ B_0 *clean* if it is in no missing pair of A_0 × B_0. At most 2J_0 vertices of A_0 and at most 2J_0 vertices of B_0 are not clean.

**Step 4. x_B = 0 is impossible** (and x_A = 0 in the same way). Let P° be the set of clean elements of P. In the components of G[A_0] we find at least |P°| − p ≥ |P| − μ_0 − p = x_A − j_A − μ_0 ≥ j_B + 1 different pairs {r, r'} of elements of P° that lie in the same component. Let R be the path in G[A_0] between r and r'. The graph G[B_0 ∪ {w}] has 1 + j_B components, because w is joined to all components of G[B_0] but j_B. So by convexity at least

 (1 + j_B) · ½ · (b_0 − 2J_0)/(1 + j_B) · ((b_0 − 2J_0)/(1 + j_B) − 1) ≥ (1 − θ)m²/(2(1 + j_B))

pairs s, s' of clean vertices of B_0 are joined by a path Q' in G[B_0 ∪ {w}]. r and r' are adjacent to all of Q', since they are clean and adjacent to w. s and s' are clean, so they are adjacent to all of R. So R and Q' give a copy of kind 2, and different choices give different copies. Hence N(G) ≥ (j_B + 1)(1 − θ)m²/(2(1 + j_B)) = (1 − θ)m²/2, a contradiction to (3).

**Step 5. x_A, x_B ≥ 1 is impossible.** Put ζ_2 = 1/(100J_0). If G[A_0] and G[B_0] both have a component with at least ζ_2m vertices, two clean vertices in the first and two clean vertices in the second give a copy of kind 2 as in Lemma 1, and there are at least a constant times m⁴ of them, a contradiction. So by symmetry we may assume that all components of G[A_0] have fewer than ζ_2m vertices. Because x_B ≥ 1, there are two elements v, v' of Q in the same component of G[B_0]. Let R' be the path in G[B_0] between them. Let A_1 be the set of the vertices t ∈ A_0 whose component contains an element of P and has only clean vertices. At most 2J_0 components contain no element of P and at most 2J_0 contain a vertex that is not clean, so |A_1| ≥ a_0 − 4J_0ζ_2m ≥ 0.95m. Let t, t' ∈ A_1. There is a path Q' in G[A_0 ∪ {w}] between them, inside one component of G[A_0], or through w and two such components. v and v' are adjacent to all of Q', since the vertices of Q' are clean or equal to w. t and t' are clean, so they are adjacent to all of R'. So R' and Q' give a copy of kind 2, and different pairs t, t' give different copies. Hence N(G) ≥ C(⌈0.95m⌉, 2) > m²/4, a contradiction to (3).

(15) shows that x_A + x_B ≥ 1, so Steps 4 and 5 cover all possibilities. Case III is impossible, and Theorem 1 is proved. ∎

## 8. What is not proved

- The exact least number f(n), and any rate for the error term o(n²). The least number for n = 4, …, 10 and exactly T(n) edges is 1, 3, 1, 3, 3, 6, 6 (computer search over all graphs, `logs/exhaustive.txt`). For 6 ≤ n ≤ 10 this is C(b, 2) with b = ⌈n/2⌉ − 1, and it is at most the number of Section 2. It is attained by K_{a,b}, a = ⌊n/2⌋ + 1, with a connected graph with a edges and one cycle, of length at least 4, inside the class of a vertices: the cycle gives C(b, 2) copies of kind 1, and there are no others. For these n the search finds 1, 1, 2, 2, 6 isomorphism classes with the least number, which is the number of these graphs, so there are no other extremal graphs. C(⌈n/2⌉ − 1, 2) is about n²/8, so for large n the graphs of Section 2 have fewer copies.
- We ask whether the graphs of Section 2 have the least number of copies for all large n. Theorem 2 proves this for 4 | n among the graphs that contain K_{n/2,n/2}. A search by simulated annealing for n = 8, …, 16, made by the second reader of this note (see NOTES.md), found no graph with T(n) edges and fewer copies than the smaller of the number of Section 2 and C(⌈n/2⌉ − 1, 2). This is evidence only.

## 9. What follows from known results

- From the known theorem N(G) ≥ 1. With T(n) + q edges it gives N(G) ≥ q + 1 (delete an edge of a copy and repeat). At q = 0 this is 1.
- Counting theorems for one fixed graph F: Mubayi (arXiv 0905.3146, Theorem 3) and Pikhurko–Yilma (arXiv 1208.4319) treat colour-critical graphs F, that is, graphs with an edge whose deletion reduces the chromatic number. They give the order (and more) of the least number of copies of F in graphs with ex(n, F) + q edges, for q up to a small constant times n. Ma–Yuan (arXiv 2310.08081) extend this to some other graphs. These theorems count copies of a single F above its own Turán number. For a saturated planar F with k ≥ 4 vertices this number is far above T(n) when n is large:

 *For every fixed saturated planar graph F with k ≥ 4 vertices, ex(n, F) − T(n) → ∞.* Take K_{⌈n/2⌉,⌊n/2⌋} and add inside one class a graph without cycles of length at most k; there are such graphs with at least a constant times n^{1+1/k} edges (Erdős). Suppose that the result contains F, and let I be the set of vertices of F in the other class. I is independent. If I is not empty, the neighbours of a vertex of I in F are all in the first class, and its link is a cycle of length less than k there. If I is empty, F has a triangle in the first class. Both are impossible.

 So for large n no single saturated planar graph with k ≥ 4 vertices is forced at T(n) edges, and Theorem 1 is about the infinite family of all saturated planar graphs. Moreover, the only colour-critical ones have chromatic number 4 (their Turán numbers are about n²/3): for chromatic number 3, an edge lies on 2 of the 2k − 4 ≥ 4 faces, and the other faces remain triangles when it is deleted.

## 10. Sources

Opened: the page on problem 1019 and its claim page in the repository plasma-ai/erdos (statement, history, the form K_4 or C_l + 2K_1, the graphs with T(n) − 1 edges); D. Mubayi, Counting substructures I: color critical graphs, arXiv 0905.3146 (introduction); the abstracts of O. Pikhurko, Z. B. Yilma, Supersaturation problem for color-critical graphs, arXiv 1208.4319, and J. Ma, L.-T. Yuan, Supersaturation beyond color-critical graphs, arXiv 2310.08081 (abstract, and the statements quoted in its introduction).

Not opened, quoted from the above or as textbook results: P. Erdős, Über die in Graphen enthaltenen saturierten planaren Graphen, Math. Nachr. 40 (1969) 13–17; P. Erdős, Some unsolved problems in graph theory and combinatorial analysis (1971); M. Simonovits, PhD thesis (unpublished; named as the source in the page above); the proof posted by Cambie in the discussion of the problem (2025). (T1), the graph removal lemma, the stability theorem, and graphs with many edges and large girth are standard.
