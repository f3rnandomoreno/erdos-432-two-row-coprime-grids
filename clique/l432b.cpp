// Adapted from an earlier exploratory program by another agent (clique formulation), without its time limit and with witnesses.
// Sweep: for x = 5, 6, ..., XMAX, with n = size already achieved, look for d even and v = x-d
// (the pair (v, x) is forced, so x is the largest of the 2n+2 numbers) plus a clique of size n
// among the odd w < v compatible with v; if found, n+1 columns fit below x, so L_{n+1} = x.
// After a success the same x is tested again, so equal consecutive thresholds are not missed.
// Usage: l432b XMAX [x0 n0]   (x0, n0: resume at x0 with n0 columns already achieved)
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <numeric>
#include <bitset>
#include <ctime>
typedef std::bitset<2048> B;
static std::vector<B> N;
static std::vector<int> pick;
static long long nodes;
static bool clq(B P, int need) {
  nodes++;
  if (need <= 0) return true;
  if ((int)P.count() < need) return false;
  std::vector<int> ord, col; B Q = P; int c = 0;
  while (Q.any()) { c++; B R = Q; for (size_t v = 0; v < N.size(); v++) if (R[v]) { ord.push_back(v); col.push_back(c); Q[v] = 0; R &= ~N[v]; } }
  for (int i = (int)ord.size() - 1; i >= 0; i--) {
    if (col[i] < need) return false;
    int v = ord[i]; pick.push_back(v);
    if (clq(P & N[v], need - 1)) return true;
    pick.pop_back(); P[v] = 0;
  }
  return false;
}
int main(int argc, char **argv) {
  int XMAX = atoi(argv[1]); int x0 = argc > 3 ? atoi(argv[2]) : 5; int n = argc > 3 ? atoi(argv[3]) : 1;
  for (int x = x0; x <= XMAX; x++) {
    clock_t t0 = clock(); nodes = 0; bool found = false; int fd = 0; std::vector<int> W;
    for (int d = 2; d <= x - 3 && !found; d += 2) {
      int v = x - d; if (!(v & 1) || v < 3 || std::gcd(v, d) != 1) continue;
      std::vector<int> V;
      for (int w = 3; w < v; w += 2) if (std::gcd(w, d) == 1 && std::gcd(w, v) == 1 && std::gcd(w, v + d) == 1 && std::gcd(w + d, v) == 1 && std::gcd(w + d, v + d) == 1) V.push_back(w);
      int m = V.size(); if (m < n) continue;
      N.assign(m, B());
      for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) { int a = V[i], b = V[j];
        if (a + d != b && std::gcd(a, b) == 1 && std::gcd(a, b + d) == 1 && std::gcd(a + d, b) == 1 && std::gcd(a + d, b + d) == 1) { N[i][j] = 1; N[j][i] = 1; } }
      B P; for (int i = 0; i < m; i++) P[i] = 1;
      pick.clear();
      if (clq(P, n)) { found = true; fd = d; for (int i : pick) W.push_back(V[i]); W.push_back(v); }
    }
    double t = (double)(clock() - t0) / CLOCKS_PER_SEC;
    if (found) { n++; printf("L_%d=%d d=%d t=%.1f nodes=%lld V:", n, x, fd, t, nodes); for (int w : W) printf(" %d", w); printf("\n"); x--; /* retest the same x for one more column */ }
    else if (t > 5) printf("x=%d no %d columns t=%.1f nodes=%lld\n", x, n + 1, t, nodes);
    fflush(stdout);
  }
}
