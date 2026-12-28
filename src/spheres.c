/* A second counter of saturated planar subgraphs with at least 4 vertices, with no limit on their size. It does not use
 * the list of triangulations: it builds every triangulated sphere in the graph by cutting the sphere open along its
 * smallest edge and filling the disc triangle by triangle. Each sphere is found twice (two orientations).
 * The function fill and its use in count were written by the second reader of this note (see NOTES.md).
 *   spheres all N E         every labelled graph with N <= 7 vertices and E edges
 *   spheres ex N            the graph of Section 2 of PROOF.md with N vertices, compared with the formula
 *   spheres thm2 A B [m]    K_{A,B} plus every choice of T(A+B) - AB further edges. For each graph: 4 * count >= AB, and
 *                           equality only if A = B is even and the further edges are two perfect matchings.
 *                           m = 1: the bound (A+1)(B+1) is tested in place of AB; this is false for A = B = 4.
 * Exit codes: 0 fine, 2 bad call, 3 a claim is violated.                                                              */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned U;
typedef struct { int r; signed char x[24]; } Cyc;
static int n; static U adj[24], avail[24]; static long cnt, cap; static Cyc st[96]; static int nv;
static void cut(int u, int v) { avail[u] &= ~(1u << v); avail[v] &= ~(1u << u); }
static void back(int u, int v) { avail[u] |= 1u << v; avail[v] |= 1u << u; }
/* st[0..sp-1]: cycles still to be filled; used: vertices used so far; avail: edges not yet used and not smaller than the first */
static void fill(int sp, U used) {
  if (cnt > cap) return;
  if (sp == 0) { if (nv >= 4) cnt++; return; }
  Cyc c = st[sp - 1]; int r = c.r; U fresh = ((1u << n) - 1) & ~used, on = 0; int bi = 0, bc = 1000;
  for (int i = 0; i < r; i++) on |= 1u << c.x[i];
  for (int i = 0; i < r; i++) {                       /* the edge of the cycle with the fewest possible triangles */
    int u = c.x[i], v = c.x[(i + 1) % r], p = c.x[(i + r - 1) % r], q = c.x[(i + 2) % r];
    U w = (avail[u] | (1u << p)) & (avail[v] | (1u << q)) & (fresh | on) & ~(1u << u) & ~(1u << v);
    int k = __builtin_popcount(w); if (!k) return; if (k < bc) { bc = k; bi = i; }
  }
  int R[24]; for (int i = 0; i < r; i++) R[i] = c.x[(bi + i) % r];
  int u = R[0], v = R[1];
  U w = (avail[u] | (1u << R[r - 1])) & (avail[v] | (1u << R[2 % r])) & (fresh | on) & ~(1u << u) & ~(1u << v);
  for (; w; w &= w - 1) {
    int z = __builtin_ctz(w);
    if (fresh >> z & 1) {                             /* triangle with a new vertex */
      Cyc d; d.r = r + 1; d.x[0] = u; d.x[1] = z; for (int i = 1; i < r; i++) d.x[i + 1] = R[i];
      cut(u, z); cut(v, z); st[sp - 1] = d; nv++; fill(sp, used | 1u << z); nv--; back(u, z); back(v, z);
    } else {                                          /* triangle with a vertex of the cycle: two smaller cycles */
      int j = 2; while (R[j] != z) j++;
      Cyc d1, d2; d1.r = j; for (int i = 1; i <= j; i++) d1.x[i - 1] = R[i];
      d2.r = r - j + 1; for (int i = j; i < r; i++) d2.x[i - j] = R[i]; d2.x[r - j] = u;
      int e1 = j != 2, e2 = j != r - 1;
      if ((e1 && !(avail[v] >> z & 1)) || (e2 && !(avail[u] >> z & 1))) continue;
      if (e1) cut(v, z); if (e2) cut(u, z);
      int t = sp - 1; if (d1.r > 2) st[t++] = d1; if (d2.r > 2) st[t++] = d2;
      fill(t, used);
      if (e1) back(v, z); if (e2) back(u, z);
    }
    st[sp - 1] = c; if (cnt > cap) return;
  }
}
/* number of copies, exact if it is at most lim, otherwise some number > lim */
static long count(long lim) {
  cnt = 0; cap = 2 * lim + 1; memcpy(avail, adj, sizeof adj);
  for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (adj[u] >> v & 1) {
    cut(u, v);
    for (U w = avail[u] & avail[v]; w; w &= w - 1) {
      int z = __builtin_ctz(w); cut(u, z); cut(v, z);
      st[0].r = 3; st[0].x[0] = u; st[0].x[1] = z; st[0].x[2] = v; nv = 3;
      fill(1, (1u << u) | (1u << v) | (1u << z));
      back(u, z); back(v, z); if (cnt > cap) return cnt / 2;
    }
  }
  if (cnt % 2) { puts("odd number of oriented spheres"); exit(2); }
  return cnt / 2;
}
static void put(int i, int j) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
static void del(int i, int j) { adj[i] &= ~(1u << j); adj[j] &= ~(1u << i); }
static int pi[400], pj[400], np, A, B, thm2, bound; static long best = 1000000000L, att, num, equal;
static void see(void) {
  long lim = best; if (thm2 && lim * 4 < bound) lim = bound / 4 + 1;
  long c = count(lim); num++;
  if (thm2) {
    int matching = A == B && A % 2 == 0;
    for (int i = 0; i < n; i++) if (__builtin_popcount(adj[i]) != (i < A ? B : A) + 1) matching = 0;
    if (4 * c < bound) { printf("Theorem 2 violated: K_{%d,%d}, %ld copies, 4 * %ld < %d\n", A, B, c, c, bound); exit(3); }
    if (4 * c == A * B) { equal++; if (!matching) { printf("Theorem 2: equality for another graph, K_{%d,%d}, %ld copies\n", A, B, c); exit(3); } }
    else if (matching) { printf("Theorem 2: no equality for the perfect matchings, K_{%d,%d}\n", A, B); exit(3); }
  }
  if (c < best) { best = c; att = 0; } if (c == best) att++;
}
static void choose(int from, int left) {
  if (!left) { see(); return; }
  for (int p = from; p + left <= np; p++) { put(pi[p], pj[p]); choose(p + 1, left - 1); del(pi[p], pj[p]); }
}
int main(int c, char **a) {
  if (c == 4 && !strcmp(a[1], "all")) {
    n = atoi(a[2]); int E = atoi(a[3]); if (n < 4 || n > 7) return 2;
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) { pi[np] = i; pj[np++] = j; }
    choose(0, E); if (!num) return 2;
    printf("second counter, all graphs, n=%d, %d edges: %ld graphs, least number %ld, attained %ld times\n", n, E, num, best, att); return 0;
  }
  if (c == 3 && !strcmp(a[1], "ex")) {
    n = atoi(a[2]); if (n < 5 || n > 20) return 2; A = (n + 1) / 2;
    for (int i = 0; i < A; i++) for (int j = A; j < n; j++) put(i, j);
    for (int i = 0; i + 1 < A; i += 2) put(i, i + 1); for (int i = A; i + 1 < n; i += 2) put(i, i + 1);
    int e = 0; for (int i = 0; i < n; i++) e += __builtin_popcount(adj[i]); e /= 2;
    if (e == (n + 1) * (n + 1) / 4 - 1) { if (A % 2) put(A - 1, A - 2); else put(n - 1, n - 2); } else if (e != (n + 1) * (n + 1) / 4) return 2;
    int q = n / 4; long M = n % 4 == 0 ? q * q : n % 4 == 3 ? (q + 1) * (q + 2) : q * (q + 2), v = count(1000000);
    printf("second counter, example, n=%d: %ld copies, formula %ld\n", n, v, M); return v == M ? 0 : 3;
  }
  if ((c == 4 || c == 5) && !strcmp(a[1], "thm2")) {
    A = atoi(a[2]); B = atoi(a[3]); n = A + B; thm2 = 1; if (B < 2 || A < B || n > 16) return 2;
    bound = c == 5 && atoi(a[4]) ? (A + 1) * (B + 1) : A * B; int E = (n + 1) * (n + 1) / 4 - A * B;
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) { if (i >= A && j < A) put(i, j); else { pi[np] = i; pj[np++] = j; } }
    choose(0, E); if (!num) return 2;
    printf("Theorem 2, K_{%d,%d} plus %d edges: %ld graphs, least number %ld, attained %ld times, equality with ab/4 %ld times\n", A, B, E, num, best, att, equal);
    return 0;
  }
  return 2;
}
