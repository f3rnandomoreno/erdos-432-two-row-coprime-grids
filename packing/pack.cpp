// Erdos 432, two-row regime of the working report: T2(x) >= n iff there are an even d > 0 and
// n odd v >= 3 with v + d <= x such that the 2n numbers v, v+d are pairwise coprime.
// (d must be even and all numbers odd, as the report shows, for n >= 2.)
// Method: for each d, a set-packing search over prime supports. Each candidate v (with
// gcd(v, v+d) = 1) is the set of primes dividing v(v+d); a valid choice is a family of n
// pairwise disjoint sets (disjoint supports force the 2n numbers to be distinct, since each is >= 3).
// Branching: take the prime contained in the fewest remaining candidates; either one of those
// candidates is chosen, or the prime is unused. Bound: chosen sets are disjoint and each has at
// least 2 primes, so at most |union of remaining supports| / 2 more can be chosen.
// Usage: pack x n        -> is T2(x) >= n?  "YES x n d v1 v2 ..." or "NO x n nodes=..."
//        pack x n top    -> is there a solution of size n whose largest number is exactly x?
//                           (then the pair (x-d, x) is forced). L_n is the least x with a YES in
//                           this mode among x >= L_{n-1}, because T2(L_{n-1}-1) < n-1.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <bitset>
#include <numeric>
#include <algorithm>
typedef std::bitset<512> S;
static std::vector<int> primes;
static long long nodes = 0;
struct Cand { int v; S m; };
static std::vector<int> chosen, best;
static S support(int a) { S s; for (int i = 0; i < (int)primes.size() && primes[i] <= a; i++) if (a % primes[i] == 0) s[i] = 1; return s; }
static bool rec(const std::vector<Cand> &C, int need) {
  nodes++;
  if (need == 0) { best = chosen; return true; }
  if ((int)C.size() < need) return false;
  S U; for (auto &c : C) U |= c.m;
  if ((int)U.count() < 2 * need) return false;
  // prime in fewest candidates
  int bp = -1, bc = 1 << 30;
  for (size_t p = 0; p < primes.size(); p++) { if (!U[p]) continue;
    int cnt = 0; for (auto &c : C) if (c.m[p]) cnt++;
    if (cnt < bc) { bc = cnt; bp = (int)p; }
  }
  for (auto &c : C) if (c.m[bp]) {
    std::vector<Cand> D; for (auto &e : C) if ((e.m & c.m).none()) D.push_back(e);
    chosen.push_back(c.v);
    if (rec(D, need - 1)) return true;
    chosen.pop_back();
  }
  std::vector<Cand> D; for (auto &e : C) if (!e.m[bp]) D.push_back(e);
  return rec(D, need);
}
int main(int argc, char **argv) {
  if (argc != 3 && argc != 4) { fprintf(stderr, "usage: pack x n [top]\n"); return 2; }
  int x = atoi(argv[1]), n = atoi(argv[2]); bool top = (argc == 4);
  if (x < 3 || x > 3000 || n < 2) return 2;
  for (int p = 2; p <= x; p++) { bool ok = true; for (int q : primes) { if (q * q > p) break; if (p % q == 0) { ok = false; break; } } if (ok) primes.push_back(p); }
  if (primes.size() > 512) return 2;
  for (int d = 2; d <= x - 3; d += 2) {
    std::vector<Cand> C;
    for (int v = 3; v + d <= x; v += 2) if (std::gcd(v, v + d) == 1) C.push_back({v, support(v) | support(v + d)});
    chosen.clear();
    bool ok;
    if (top) {
      int v0 = x - d;
      if (v0 < 3 || !(v0 & 1) || std::gcd(v0, x) != 1) continue;
      S m0 = support(v0) | support(x);
      std::vector<Cand> D; for (auto &e : C) if ((e.m & m0).none()) D.push_back(e);
      chosen.push_back(v0);
      ok = rec(D, n - 1);
    } else ok = rec(C, n);
    if (ok) {
      printf("YES x=%d n=%d d=%d nodes=%lld v:", x, n, d, nodes);
      std::sort(best.begin(), best.end()); for (int v : best) printf(" %d", v); printf("\n"); return 0;
    }
  }
  printf("NO x=%d n=%d nodes=%lld\n", x, n, nodes);
  return 0;
}
