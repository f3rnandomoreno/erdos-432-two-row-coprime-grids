// t2.cpp -- exact decider for the two-row coprime-grid thresholds L_n (Erdos #432).
//
// Quantity.  T_2(x) = largest n such that there are d > 0 and integers
// 2 <= v_1 < ... < v_n with v_i + d <= x and the 2n numbers {v_i, v_i + d}
// distinct and pairwise coprime.  L_n = min{ x : T_2(x) >= n }.
//
// ---------------------------------------------------------------------------
// REDUCTION 1 (sweep over the exact maximum y).
//   Call a "configuration of size n with top y" a valid configuration whose
//   largest entry is exactly y.  The largest entry is v_max + d, so the pair
//   (y-d, y) belongs to it ("top pair").  Let E(n,y) be "a configuration of
//   size n with top y exists".
//   (a) T_2(x) >= n  <=>  E(n,y) for some y <= x  (take y = largest entry).
//       Hence L_n = min{ y : E(n,y) }.
//   (b) E(n,y) => E(n-1,y) for n >= 2: delete any pair other than the top
//       pair; the largest entry is still y and the rest stays valid.
//   The sweep visits y = 3,4,5,... in increasing order keeping b = the
//   number of thresholds found so far, and at each y runs
//         while E(b+1, y): b++, record L_b = y.
//   Claim: L_n is recorded exactly at y = min{y : E(n,y)}.
//   Proof (induction over the sweep).  Invariant: when the sweep arrives at
//   y with counter b, E(b+1, y') is false for all y' < y.  At a y' < y the
//   loop stopped with some counter b' <= b because E(b'+1, y') was false,
//   and by (b) applied repeatedly E(b+1, y') is false too.  So the first y
//   at which E(b+1,y) is true is recorded as L_{b+1}, and it is the least
//   such y.  Because the while-loop re-tests the SAME y after a success,
//   two (or more) equal consecutive thresholds L_n = L_{n+1} are found
//   correctly: E(n+1,y) is tested at y = L_n before moving on, and if it is
//   false there, (a)+(b) and the invariant give L_{n+1} > L_n.
//   Certificate of T_2(L_n - 1) < n: for every y' < L_n, E(n,y') is false
//   (directly tested, or implied by a failed E(b'+1,y') with b'+1 <= n via
//   (b)); by (a) T_2(L_n - 1) < n.  The log records every failed test.
//
// REDUCTION 2 (parity; n >= 2, proved in the report and re-proved here).
//   If d were odd, each pair {v, v+d} contains an even number; two pairs
//   give two even numbers, not coprime.  So d is even; then v even would
//   make v and v+d both even, so every v is odd.  Hence for n >= 2 the
//   maximum y is odd, E(n, even y) is false, and only even d and odd v
//   need to be enumerated.  (The independent "generic" mode below and the
//   Python brute force do NOT use this reduction.)
//
// REDUCTION 3 (prime supports).  Numbers > 1 are pairwise coprime iff their
//   sets of prime factors are pairwise disjoint.  For fixed even d, a pair
//   with odd v is usable iff gcd(v, v+d) = gcd(v, d) = 1, and its "support"
//   S_v = primes(v) U primes(v+d) (all odd, |S_v| >= 2).  A family of pairs
//   is valid iff the supports are pairwise disjoint: disjointness gives
//   pairwise coprimality of all 2n entries, and distinctness follows since
//   every entry is > 1 (a repeated entry would share its primes).
//   With top pair (y-d, y) fixed (requires gcd(y,d)=1 and y-d >= 3), we need
//   n-1 further pairs with v + d <= y - 2 (entries below y, odd) whose
//   supports are disjoint from S_top and from each other.
//
// REDUCTION 4 (structure: matching on paths + few composite pairs).
//   Split the admissible pairs into
//     type P: v and v+d both prime.  Its support is the 2-set {v, v+d}: an
//       edge of the graph G_d on odd primes with edges p -- p+d.  Every
//       vertex of G_d has at most two neighbours (p-d, p+d) and edges go
//       from smaller to larger, so G_d is a disjoint union of PATHS
//       p, p+d, p+2d, ... (chains).  Disjoint type-P pairs = a matching in
//       G_d, and a maximum matching in a path with k vertices has floor(k/2)
//       edges.  After deleting a vertex set D, each chain splits into runs of
//       consecutive surviving vertices and M(G_d - D) = sum floor(run/2).
//     type C: v or v+d composite.  A composite m <= y has a prime factor
//       <= sqrt(y), so key(v) := min S_v is an odd prime q <= sqrt(y).
//       Two chosen type-C pairs with the same key share q, so at most one
//       type-C pair per key ("level") is chosen.
//   Exact search: DFS over the levels q_1 < q_2 < ... (odd primes <= sqrt y);
//   at level q choose one compatible type-C pair with key q or none; at
//   every node the best completion with type-P pairs only is exactly
//   M(G_d - D) with D = union of chosen supports (and S_top, removed from
//   the start).  Success as soon as chosen + M(G_d - D) >= n - 1.
//
// PRUNING 1 (vertex-cover bound; LP duality on paths).  Let W be a minimum
//   vertex cover of G_d - D, |W| = M(G_d - D) (paths are bipartite: Konig;
//   explicitly, in each run take positions 1,3,5,... counted from 0 (the 2nd, 4th, ... vertices) which cover every edge
//   and have floor(run/2) elements).  For any further disjoint set C' of
//   type-C pairs from the remaining levels with union R, W \ R is a vertex
//   cover of G_d - D - R, so M(G_d - D - R) <= |W| - sum_{c in C'} |W n S_c|.
//   Hence the value of any completion is at most
//      chosen + M + sum_{c in C'} (1 - |W n S_c|)
//   <= chosen + M + #{remaining levels having a compatible pair c with
//                     S_c n W = empty},
//   because each level contributes at most one c and a c meeting W
//   contributes <= 0.  If this is < n-1 the node is pruned.
//
// PRUNING 2 (dominance at a level).  Let Rel = (surviving vertices of G_d) U
//   (union of supports of compatible pairs in levels after q).  Every prime
//   used later in any completion lies in Rel.  For a candidate c at level q
//   let R_c = S_c n Rel.  If R_c is a subset of R_c' then any completion of
//   "choose c'" stays valid with c' replaced by c (the primes of c outside
//   Rel are used by nobody else; those inside Rel were free since they are in
//   S_c'), with the same size.  So only candidates with inclusion-minimal R_c
//   (one per distinct R_c) are branched on.  If some R_c is empty, choosing
//   that c is at least as good as every alternative including "skip" (adding
//   it to any completion keeps validity and adds 1), so it is the only branch.
//
// No other pruning or heuristic is used; every claimed success is
// re-verified by direct pairwise gcd computation (verify()).
// ---------------------------------------------------------------------------

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static const int MAXV = 3000;  // largest integer handled
static const int W = 7;        // 448 bits >= number of odd primes <= 3000 (429)

struct BS {
  uint64_t w[W];
  void clear() { memset(w, 0, sizeof w); }
  void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
  bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
  bool meets(const BS& o) const {
    for (int k = 0; k < W; k++) if (w[k] & o.w[k]) return true;
    return false;
  }
  bool subsetOf(const BS& o) const {
    for (int k = 0; k < W; k++) if (w[k] & ~o.w[k]) return false;
    return true;
  }
  bool empty() const {
    for (int k = 0; k < W; k++) if (w[k]) return false;
    return true;
  }
  bool operator==(const BS& o) const { return memcmp(w, o.w, sizeof w) == 0; }
  BS operator|(const BS& o) const { BS r; for (int k = 0; k < W; k++) r.w[k] = w[k] | o.w[k]; return r; }
  BS operator&(const BS& o) const { BS r; for (int k = 0; k < W; k++) r.w[k] = w[k] & o.w[k]; return r; }
  BS andNot(const BS& o) const { BS r; for (int k = 0; k < W; k++) r.w[k] = w[k] & ~o.w[k]; return r; }
  int count() const { int c = 0; for (int k = 0; k < W; k++) c += __builtin_popcountll(w[k]); return c; }
};

// Ablation switches (for cross-checking the prunings; default: all prunings on).
//   T2_NOVC=1  : PRUNING 1 weakened to the naive bound chosen + M + #levels
//                having any compatible pair (no vertex-cover test).
//   T2_NODOM=1 : PRUNING 2 disabled (branch on every compatible pair, then skip).
static bool optNoVC = false, optNoDom = false;

static int spf[MAXV + 1];
static int pidx[MAXV + 1];  // index of odd prime p, -1 otherwise
static vector<int> oddPrimes;
static BS supp[MAXV + 1];   // odd prime support of m (m odd)

static void initPrimes() {
  for (int i = 0; i <= MAXV; i++) { spf[i] = 0; pidx[i] = -1; }
  for (int i = 2; i <= MAXV; i++)
    if (!spf[i]) for (int j = i; j <= MAXV; j += i) if (!spf[j]) spf[j] = i;
  for (int p = 3; p <= MAXV; p++)
    if (spf[p] == p) { pidx[p] = (int)oddPrimes.size(); oddPrimes.push_back(p); }
  if ((int)oddPrimes.size() > 64 * W) { fprintf(stderr, "W too small\n"); exit(2); }
  for (int m = 1; m <= MAXV; m++) {
    supp[m].clear();
    int t = m;
    while (t > 1) { int p = spf[t]; if (p != 2) supp[m].set(pidx[p]); while (t % p == 0) t /= p; }
  }
}
static bool isPrime(int m) { return m >= 2 && spf[m] == m; }

// Independent check of a witness: distinct, pairwise gcd 1, bounds.
static bool verify(int n, int x, int d, const vector<int>& v) {
  if ((int)v.size() != n || d <= 0) return false;
  vector<long> e;
  for (int a : v) { if (a < 2 || a + d > x) return false; e.push_back(a); e.push_back(a + d); }
  for (size_t i = 0; i < e.size(); i++)
    for (size_t j = i + 1; j < e.size(); j++)
      if (e[i] == e[j] || std::gcd(e[i], e[j]) != 1) return false;
  return true;
}

// ---------------------------------------------------------------------------
// Structured solver for E(t, y) at a fixed even d.
struct Solver {
  int y, d, need;          // need = t - 1 further pairs
  vector<vector<int>> chains;   // chains of G_d (lists of primes, increasing)
  BS gverts;               // all vertices of G_d
  vector<vector<int>> lvl;      // lvl[i] = list of v (type C) with key = keys[i]
  vector<int> keys;
  long long nodes = 0;
  vector<int> chosenC;     // stack of chosen type-C v's
  vector<int> sol;         // witness v's (excluding top) on success

  void build() {
    BS top = supp[y - d] | supp[y];
    keys.clear();
    for (int q : oddPrimes) { if ((long)q * q > y) break; keys.push_back(q); }
    lvl.assign(keys.size(), {});
    vector<char> edge(y + 1, 0);  // edge[p] = 1 if p -- p+d is a type-P pair
    gverts.clear();
    for (int v = 3; v + d <= y - 2; v += 2) {
      if (std::gcd(v, d) != 1) continue;       // v and v+d must be coprime
      if (supp[v].meets(top) || supp[v + d].meets(top)) continue;
      if (isPrime(v) && isPrime(v + d)) {
        edge[v] = 1; gverts.set(pidx[v]); gverts.set(pidx[v + d]);
      } else {
        BS s = supp[v] | supp[v + d];
        int key = -1;
        for (int k = 0; k < W && key < 0; k++) if (s.w[k]) key = 64 * k + __builtin_ctzll(s.w[k]);
        int q = oddPrimes[key];
        int li = (int)(lower_bound(keys.begin(), keys.end(), q) - keys.begin());
        if (li >= (int)keys.size() || keys[li] != q) { fprintf(stderr, "key bug y=%d d=%d v=%d\n", y, d, v); exit(3); }
        lvl[li].push_back(v);
      }
    }
    chains.clear();
    for (int p = 3; p + d <= y - 2; p += 2) {
      if (!edge[p]) continue;
      if (p - d >= 3 && edge[p - d]) continue;  // not the start of a chain
      vector<int> ch; int q = p;
      ch.push_back(q);
      while (q + d <= y - 2 && edge[q]) { q += d; ch.push_back(q); }
      chains.push_back(ch);
    }
  }

  // matching size of G_d - dead, and the vertex cover Wc (positions 1,3,.. of each run)
  int matching(const BS& dead, BS& Wc, vector<pair<int,int>>* edges) const {
    Wc.clear(); int M = 0;
    for (const auto& ch : chains) {
      int run = 0; int start = 0;
      for (size_t k = 0; k <= ch.size(); k++) {
        bool alive = (k < ch.size()) && !dead.test(pidx[ch[k]]);
        if (alive) {
          if (run == 0) start = (int)k;
          run++;
          if (run % 2 == 0) Wc.set(pidx[ch[k]]);
        } else {
          M += run / 2;
          if (edges) for (int j = 0; j + 1 < run; j += 2) edges->push_back({ch[start + j], ch[start + j + 1]});
          run = 0;
        }
      }
    }
    return M;
  }

  bool dfs(int li, int c, const BS& dead) {
    nodes++;
    BS Wc;
    int M = matching(dead, Wc, nullptr);
    if (c + M >= need) {
      vector<pair<int,int>> ed; BS tmp;
      matching(dead, tmp, &ed);
      sol = chosenC;
      for (auto& e : ed) sol.push_back(e.first);
      sort(sol.begin(), sol.end());
      sol.resize(need);  // any subfamily of a valid family is valid
      return true;
    }
    int K = (int)keys.size();
    if (li >= K) return false;
    // PRUNING 1
    int ub = c + M;
    for (int j = li; j < K && ub < need; j++)
      for (int v : lvl[j]) {
        BS s = supp[v] | supp[v + d];
        if (!s.meets(dead) && (optNoVC || !s.meets(Wc))) { ub++; break; }
      }
    if (ub < need) return false;
    // PRUNING 2: relevant primes
    if (optNoDom) {
      for (int v : lvl[li]) {
        BS s = supp[v] | supp[v + d];
        if (s.meets(dead)) continue;
        chosenC.push_back(v);
        bool ok = dfs(li + 1, c + 1, dead | s);
        chosenC.pop_back();
        if (ok) return true;
      }
      return dfs(li + 1, c, dead);
    }
    BS rel = gverts.andNot(dead);
    for (int j = li + 1; j < K; j++)
      for (int v : lvl[j]) {
        BS s = supp[v] | supp[v + d];
        if (!s.meets(dead)) rel = rel | s;
      }
    vector<pair<BS,int>> cand;  // (R_c, v)
    for (int v : lvl[li]) {
      BS s = supp[v] | supp[v + d];
      if (s.meets(dead)) continue;
      cand.push_back({s & rel, v});
    }
    for (auto& cr : cand)
      if (cr.first.empty()) {  // dominates everything, including skip
        chosenC.push_back(cr.second);
        bool ok = dfs(li + 1, c + 1, dead | supp[cr.second] | supp[cr.second + d]);
        chosenC.pop_back();
        return ok;
      }
    sort(cand.begin(), cand.end(), [](const pair<BS,int>& a, const pair<BS,int>& b) {
      int ca = a.first.count(), cb = b.first.count();
      return ca != cb ? ca < cb : a.second < b.second; });
    vector<pair<BS,int>> keep;
    for (auto& cr : cand) {
      bool dom = false;
      for (auto& k : keep) if (k.first.subsetOf(cr.first)) { dom = true; break; }
      if (!dom) keep.push_back(cr);
    }
    for (auto& cr : keep) {
      chosenC.push_back(cr.second);
      bool ok = dfs(li + 1, c + 1, dead | supp[cr.second] | supp[cr.second + d]);
      chosenC.pop_back();
      if (ok) return true;
    }
    return dfs(li + 1, c, dead);  // skip level
  }
};

struct Result { bool found = false; int d = 0; vector<int> v; long long nodes = 0; int dTried = 0; };

// E(t,y) with the structured solver; if onlyD > 0 restrict to that d (planted tests).
static Result decideStructured(int t, int y, int onlyD = 0) {
  Result R;
  if (t <= 1 || y % 2 == 0) return R;  // sweep uses t >= 2; even top impossible (Reduction 2)
  for (int d = 2; d <= y - 3; d += 2) {
    if (onlyD && d != onlyD) continue;
    if (std::gcd(y, d) != 1) continue;
    Solver S; S.y = y; S.d = d; S.need = t - 1;
    S.build();
    R.dTried++;
    BS dead; dead.clear();
    bool ok = S.dfs(0, 0, dead);
    R.nodes += S.nodes;
    if (ok) {
      R.found = true; R.d = d; R.v = S.sol; R.v.push_back(y - d);
      sort(R.v.begin(), R.v.end());
      return R;
    }
  }
  return R;
}

// ---------------------------------------------------------------------------
// Generic solver (cross-check): NO parity reduction, NO prime supports, NO
// path structure.  For every d in [1, y-2] with gcd(y-d, y) = 1 and y-d >= 2:
// vertices v in [2, y-d-1] (so v+d <= y-1) with v, v+d, y-d, y pairwise
// coprime (by gcd); edges = all four cross gcds equal 1.  A clique of size t-1
// is searched by include/exclude recursion with a greedy-colouring bound (a
// clique has at most one vertex per colour class).
struct Clique {
  int n; vector<vector<uint64_t>> adj; int WW; long long nodes = 0; int need;
  vector<int> cur, best;
  bool rec(vector<int>& P) {
    nodes++;
    if ((int)cur.size() >= need) { best = cur; return true; }
    if ((int)(cur.size() + P.size()) < need) return false;
    // greedy colouring of P, in order
    vector<int> order, col;
    {
      vector<int> rest = P; int c = 0;
      while (!rest.empty()) {
        c++; vector<int> cls, nxt;
        for (int u : rest) {
          bool ok = true;
          for (int w : cls) if ((adj[u][w >> 6] >> (w & 63)) & 1) { ok = false; break; }
          if (ok) cls.push_back(u); else nxt.push_back(u);
        }
        for (int u : cls) { order.push_back(u); col.push_back(c); }
        rest = nxt;
      }
    }
    for (int i = (int)order.size() - 1; i >= 0; i--) {
      if ((int)cur.size() + col[i] < need) return false;
      int u = order[i];
      vector<int> NP;
      for (int j = 0; j < i; j++) { int w = order[j]; if ((adj[u][w >> 6] >> (w & 63)) & 1) NP.push_back(w); }
      cur.push_back(u);
      if (rec(NP)) return true;
      cur.pop_back();
    }
    return false;
  }
};

static Result decideGeneric(int t, int y, int onlyD = 0) {
  Result R;
  if (t <= 1) return R;
  for (int d = 1; d <= y - 2; d++) {
    if (onlyD && d != onlyD) continue;
    long a = y - d, b = y;
    if (std::gcd(a, b) != 1) continue;
    vector<int> vs;
    for (int v = 2; v + d <= y - 1; v++) {
      long p = v, q = v + d;
      if (std::gcd(p, q) == 1 && std::gcd(p, a) == 1 && std::gcd(p, b) == 1 && std::gcd(q, a) == 1 && std::gcd(q, b) == 1)
        vs.push_back(v);
    }
    R.dTried++;
    if ((int)vs.size() < t - 1) continue;
    Clique C; C.n = (int)vs.size(); C.WW = (C.n + 63) / 64; C.need = t - 1;
    C.adj.assign(C.n, vector<uint64_t>(C.WW, 0));
    for (int i = 0; i < C.n; i++)
      for (int j = i + 1; j < C.n; j++) {
        long p = vs[i], q = vs[i] + d, r = vs[j], s = vs[j] + d;
        if (std::gcd(p, r) == 1 && std::gcd(p, s) == 1 && std::gcd(q, r) == 1 && std::gcd(q, s) == 1) {
          C.adj[i][j >> 6] |= 1ULL << (j & 63); C.adj[j][i >> 6] |= 1ULL << (i & 63);
        }
      }
    vector<int> P(C.n); iota(P.begin(), P.end(), 0);
    bool ok = C.rec(P);
    R.nodes += C.nodes;
    if (ok) {
      R.found = true; R.d = d; R.v.push_back(y - d);
      for (int i : C.best) R.v.push_back(vs[i]);
      sort(R.v.begin(), R.v.end());
      return R;
    }
  }
  return R;
}

// ---------------------------------------------------------------------------
static double now() {
  return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();
}

static string joinv(const vector<int>& v) {
  string s; for (int a : v) { s += " "; s += to_string(a); } return s;
}

// sweep: modes "structured" or "generic".  Files in outdir:
//   sweep.log   one line per y: y, targets tested (with result), #d, nodes, seconds
//   thresholds.txt   n L_n d v_1..v_n   (appended on discovery)
//   ckpt.txt    "y b cumulative_seconds" after each completed y (resume point)
static int sweep(bool generic, int ymax, const string& outdir, int stopN) {
  int y0 = 3, b = 1; double cum = 0;
  string ck = outdir + "/ckpt.txt";
  {
    ifstream in(ck);
    int yy, bb; double cc;
    if (in >> yy >> bb >> cc) { y0 = yy + 1; b = bb; cum = cc; fprintf(stderr, "resume at y=%d b=%d\n", y0, b); }
  }
  FILE* lg = fopen((outdir + "/sweep.log").c_str(), "a");
  FILE* th = fopen((outdir + "/thresholds.txt").c_str(), "a");
  if (!lg || !th) { fprintf(stderr, "cannot open output files\n"); return 1; }
  if (y0 == 3) fprintf(lg, "# mode=%s ; L_1 = 3 (trivial: v=2,d=1). For y: tests E(t,y) for t=b+1,b+2,... until false\n", generic ? "generic" : "structured");
  for (int y = y0; y <= ymax && b < stopN; y++) {
    double t0 = now();
    string tests; long long nodes = 0; int dtr = 0;
    while (true) {
      int t = b + 1;
      Result R = generic ? decideGeneric(t, y) : decideStructured(t, y);
      nodes += R.nodes; dtr += R.dTried;
      if (R.found) {
        if (!verify(t, y, R.d, R.v) || *max_element(R.v.begin(), R.v.end()) + R.d != y) {
          fprintf(stderr, "VERIFY FAILED t=%d y=%d\n", t, y); return 4;
        }
        b = t;
        fprintf(th, "%d %d %d%s\n", t, y, R.d, joinv(R.v).c_str()); fflush(th);
        tests += " E(" + to_string(t) + ")=1[d=" + to_string(R.d) + "]";
      } else {
        tests += " E(" + to_string(t) + ")=0";
        break;
      }
    }
    double dt = now() - t0; cum += dt;
    fprintf(lg, "y=%d b=%d%s dtried=%d nodes=%lld sec=%.3f cum=%.1f\n", y, b, tests.c_str(), dtr, nodes, dt, cum);
    fflush(lg);
    FILE* c = fopen((ck + ".tmp").c_str(), "w");
    fprintf(c, "%d %d %.3f\n", y, b, cum); fclose(c);
    rename((ck + ".tmp").c_str(), ck.c_str());
  }
  fclose(lg); fclose(th);
  return 0;
}

int main(int argc, char** argv) {
  initPrimes();
  optNoVC = getenv("T2_NOVC") && atoi(getenv("T2_NOVC"));
  optNoDom = getenv("T2_NODOM") && atoi(getenv("T2_NODOM"));
  if (optNoVC || optNoDom) fprintf(stderr, "ablation: noVC=%d noDom=%d\n", optNoVC, optNoDom);
  if (argc < 2) {
    fprintf(stderr,
      "usage:\n  t2 sweep OUTDIR YMAX [STOPN]          structured sweep\n"
      "  t2 gsweep OUTDIR YMAX [STOPN]         generic clique sweep (cross-check)\n"
      "  t2 decide T Y [D]                     structured E(T,Y) (optionally only gap D)\n"
      "  t2 gdecide T Y                        generic E(T,Y)\n"
      "  t2 verify X D v1 v2 ...               check a witness\n"
      "  t2 planted SEED TRIALS [YMAX]         planted-witness tests\n"
      "  t2 dcompare SEED TRIALS YLO YHI        per-(y,d) optimum: structured vs generic\n"
      "  t2 cert THRESHOLDS_FILE               direct certificate T_2(L-1)<n<=T_2(L) per line\n");
    return 1;
  }
  string m = argv[1];
  if (m == "sweep" || m == "gsweep") {
    if (argc < 4) return 1;
    int stopN = argc >= 5 ? atoi(argv[4]) : 1000000;
    return sweep(m == "gsweep", atoi(argv[3]), argv[2], stopN);
  }
  if (m == "decide" || m == "gdecide") {
    int t = atoi(argv[2]), y = atoi(argv[3]), D = argc >= 5 ? atoi(argv[4]) : 0;
    double t0 = now();
    Result R = (m == "gdecide") ? decideGeneric(t, y) : decideStructured(t, y, D);
    printf("E(%d,%d)%s = %d  d=%d v=%s  dtried=%d nodes=%lld sec=%.3f verify=%d\n", t, y,
           D ? (" [d=" + to_string(D) + "]").c_str() : "", R.found ? 1 : 0, R.d, joinv(R.v).c_str(),
           R.dTried, R.nodes, now() - t0, R.found ? (int)verify(t, y, R.d, R.v) : -1);
    return 0;
  }
  if (m == "cert") {
    // Direct certificate, independent of the sweep induction: for each line
    // "n L ..." of the thresholds file, test E(n,y) for EVERY y in [3, L-1]
    // (all must be false; by (a) this is T_2(L-1) < n) and E(n,L) (must be
    // true, witness re-verified).
    ifstream in(argv[2]); string line; int bad = 0;
    while (getline(in, line)) {
      istringstream is(line); int n, L; if (!(is >> n >> L)) continue;
      double t0 = now(); long long nodes = 0; int tested = 0, falses = 0;
      for (int y = 3; y < L; y++) {
        Result R = decideStructured(n, y); nodes += R.nodes; tested++;
        if (R.found) { printf("n=%d: UNEXPECTED E(n,%d)=1\n", n, y); bad++; } else falses++;
      }
      Result R = decideStructured(n, L); nodes += R.nodes;
      bool ok = R.found && verify(n, L, R.d, R.v);
      if (!ok) bad++;
      printf("n=%d L=%d : E(n,y)=0 for all %d y in [3,%d] (%d) ; E(n,L)=%d d=%d verified=%d ; nodes=%lld sec=%.3f\n",
             n, L, tested, L - 1, falses, R.found ? 1 : 0, R.d, (int)ok, nodes, now() - t0);
      fflush(stdout);
    }
    printf("cert: %s\n", bad ? "FAILURES" : "ALL OK");
    return bad ? 6 : 0;
  }
  if (m == "planted") {
    // Planted tests.  Random valid configurations are built greedily (random
    // even d, random top y, odd v's in random order, added when the pair is
    // compatible with everything chosen).  For each planted configuration of
    // size k with top y and gap d:
    //   - the structured solver restricted to d must find E(k,y) true;
    //   - E(k+1,y) restricted to d must agree between the structured solver
    //     and the generic clique solver (both exact).
    unsigned long long seed = strtoull(argv[2], 0, 10); int trials = atoi(argv[3]);
    int ymaxP = argc >= 5 ? atoi(argv[4]) : 400;
    auto rnd = [&]() { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return seed; };
    int fails = 0, agreeTrue = 0, agreeFalse = 0;
    for (int tr = 0; tr < trials; tr++) {
      int y = 11 + 2 * (int)(rnd() % ((ymaxP - 11) / 2));        // odd
      int d = 2 + 2 * (int)(rnd() % ((y - 5) / 2));               // even, d <= y-3
      if (std::gcd(y, d) != 1) { tr--; continue; }
      vector<long> ent = {y - d, y}; vector<int> vs = {y - d};
      vector<int> odds; for (int v = 3; v + d <= y - 2; v += 2) odds.push_back(v);
      for (int i = (int)odds.size() - 1; i > 0; i--) swap(odds[i], odds[rnd() % (i + 1)]);
      for (int v : odds) {
        bool ok = std::gcd(v, v + d) == 1;
        for (long e : ent) if (!ok) break; else if (std::gcd((long)v, e) != 1 || std::gcd((long)v + d, e) != 1) ok = false;
        if (ok) { vs.push_back(v); ent.push_back(v); ent.push_back(v + d); }
      }
      int k = (int)vs.size(); sort(vs.begin(), vs.end());
      if (!verify(k, y, d, vs)) { printf("planted generator bug\n"); return 7; }
      if (k < 2) { continue; }
      Result A = decideStructured(k, y, d);
      Result B1 = decideStructured(k + 1, y, d);
      Result B2 = decideGeneric(k + 1, y, d);
      bool okA = A.found && verify(k, y, A.d, A.v);
      bool agree = B1.found == B2.found;
      if (B1.found && !verify(k + 1, y, B1.d, B1.v)) agree = false;
      if (!okA || !agree) { fails++; printf("FAIL trial=%d y=%d d=%d k=%d planted=%s A=%d B1=%d B2=%d\n", tr, y, d, k, joinv(vs).c_str(), A.found, B1.found, B2.found); }
      else if (B1.found) agreeTrue++; else agreeFalse++;
    }
    printf("planted: trials=%d fails=%d ; E(k+1) agree-true=%d agree-false=%d\n", trials, fails, agreeTrue, agreeFalse);
    return fails ? 8 : 0;
  }
  if (m == "dcompare") {
    // Per-instance cross-check at the optimum: for random odd y and even d
    // with gcd(y,d)=1, let m = largest t with structured E(t,y) restricted
    // to d true (m >= 1: the top pair alone).  The generic clique solver,
    // restricted to the same d, must give E(m,y)=true (if m>=2) and
    // E(m+1,y)=false.
    unsigned long long seed = strtoull(argv[2], 0, 10); int trials = atoi(argv[3]);
    int ylo = atoi(argv[4]), yhi = atoi(argv[5]);
    auto rnd = [&]() { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return seed; };
    int fails = 0; long hist[200] = {0};
    for (int tr = 0; tr < trials; tr++) {
      int y = ylo + 2 * (int)(rnd() % ((yhi - ylo) / 2 + 1)); if (y % 2 == 0) y++;
      int d = 2 + 2 * (int)(rnd() % ((y - 5) / 2));
      if (std::gcd(y, d) != 1) { tr--; continue; }
      int mm = 1;
      while (true) { Result R = decideStructured(mm + 1, y, d); if (!R.found) break; if (!verify(mm + 1, y, d, R.v)) { fails++; break; } mm++; }
      bool g1 = mm < 2 || decideGeneric(mm, y, d).found;
      bool g2 = decideGeneric(mm + 1, y, d).found;
      if (!g1 || g2) { fails++; printf("FAIL y=%d d=%d m=%d g(m)=%d g(m+1)=%d\n", y, d, mm, g1, g2); }
      if (mm < 200) hist[mm]++;
    }
    printf("dcompare: trials=%d fails=%d ; distribution of per-d optimum m:", trials, fails);
    for (int i = 0; i < 200; i++) if (hist[i]) printf(" %d:%ld", i, hist[i]);
    printf("\n");
    return fails ? 9 : 0;
  }
  if (m == "verify") {
    int x = atoi(argv[2]), d = atoi(argv[3]);
    vector<int> v; for (int i = 4; i < argc; i++) v.push_back(atoi(argv[i]));
    sort(v.begin(), v.end());
    bool ok = verify((int)v.size(), x, d, v);
    printf("verify n=%zu x=%d d=%d : %s\n", v.size(), x, d, ok ? "OK" : "FAIL");
    return ok ? 0 : 5;
  }
  return 1;
}
