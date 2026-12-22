// arb-432: decisor exacto propio para T_2(y) (problema 432, régimen de dos filas).
// Escrito por el árbitro sin consultar el código de los autores.
//
// Problema: ¿existen d>0 y V ⊆ [2, y-d], |V| = n, con los 2n números v, v+d
// distintos y coprimos dos a dos?
//
// Reducción (demostrada en dictamen.md, §Reducción):
//  (R1) n>=2 ⇒ d par y todo v impar (≥3).  gcd(v,v+d)=gcd(v,d) ⇒ todo número
//       usado es coprimo con d; los primos que dividen a d no se usan.
//  (R2) Par "P": v y v+d primos. Par "C": el resto; tiene un primo ≤ √y que no
//       divide a d; nivel(e) = menor primo del soporte (≤ √y).
//       Dos pares C de una solución tienen soportes disjuntos ⇒ niveles distintos.
//  (R3) Los pares P de una solución forman un emparejamiento en G_d (primos
//       admisibles, aristas p—p+d) que evita los primos usados por los pares C;
//       G_d es unión disjunta de caminos ⇒ emparejamiento máximo = Σ floor(L/2)
//       sobre los tramos maximales de vértices no borrados.
//  (R4) Recíprocamente, pares C de soportes disjuntos + emparejamiento en G_d
//       menos esos primos = solución válida.
// Búsqueda: DFS por niveles (primos pequeños en orden creciente); en cada nivel
// se elige a lo sumo un par C compatible.
// Cota (dualidad LP / König): para cualquier recubrimiento por vértices mínimo K
// de G_d − U,  valor ≤ c + |K| + #{niveles restantes con algún candidato
// compatible cuyo soporte no corta a K}.  Se evalúan dos K y se toma el mínimo.
// Dominancia: R = primos en aristas de G_d − U ∪ soportes de candidatos
// compatibles de niveles posteriores. Si soporte(e)∩R ⊆ soporte(e')∩R, e domina
// a e'. Si soporte(e)∩R = ∅, e domina también a "saltar" el nivel.
// Ambas reglas se pueden desactivar (flags) para el control.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <string>
#include <numeric>
using namespace std;

static const int MAXY = 3200;
static const int W = 8; // 512 bits
static bool isP[MAXY + 1];
static int pid[MAXY + 1];
static vector<int> primes;
static vector<int> fac[MAXY + 1];

struct Bits {
    uint64_t w[W];
    void clear() { memset(w, 0, sizeof w); }
    void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    bool get(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    bool inter(const Bits& o) const { for (int k = 0; k < W; k++) if (w[k] & o.w[k]) return true; return false; }
    void orr(const Bits& o) { for (int k = 0; k < W; k++) w[k] |= o.w[k]; }
};

static bool USE_DOM = true, USE_VC = true;
static long long nodes = 0;

static void sieve() {
    for (int i = 2; i <= MAXY; i++) isP[i] = true;
    for (int i = 2; i * i <= MAXY; i++) if (isP[i]) for (int j = i * i; j <= MAXY; j += i) isP[j] = false;
    memset(pid, -1, sizeof pid);
    for (int i = 3; i <= MAXY; i++) if (isP[i]) { pid[i] = (int)primes.size(); primes.push_back(i); }
    for (int m = 2; m <= MAXY; m++) {
        int t = m;
        for (int p = 2; p * p <= t; p++) if (t % p == 0) { fac[m].push_back(p); while (t % p == 0) t /= p; }
        if (t > 1) fac[m].push_back(t);
    }
}

static int gcdi(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

struct Inst {
    int y, d, n;
    vector<int> levels;           // primos pequeños q (q*q<=y, q impar, q∤d), crecientes
    vector<vector<int>> runs;     // tramos de G_d (índices de primo)
    struct Cand { int v; Bits s; vector<int> sl; };
    vector<vector<Cand>> cand;    // por nivel
    vector<pair<int,int>> sol;    // solución encontrada (pares (v, v+d))
};

// Emparejamiento máximo y recubrimiento K de G_d − U. variante 0: tramos pares con
// patrón "izquierdo" (posiciones 0,2,4..); variante 1: patrón "derecho" (1,3,5..).
static int matchK(const Inst& I, const Bits& U, Bits* K, int variant, vector<pair<int,int>>* edges) {
    int M = 0;
    if (K) K->clear();
    for (const auto& r : I.runs) {
        int L = (int)r.size();
        int i = 0;
        while (i < L) {
            while (i < L && U.get(r[i])) i++;
            int st = i;
            while (i < L && !U.get(r[i])) i++;
            int len = i - st;
            if (len <= 0) continue;
            M += len / 2;
            if (edges) for (int t = 0; t + 1 < len; t += 2) edges->push_back({primes[r[st + t]], primes[r[st + t + 1]]});
            if (K) {
                if (len % 2 == 1) { for (int t = 1; t < len; t += 2) K->set(r[st + t]); }
                else if (variant == 0) { for (int t = 0; t < len; t += 2) K->set(r[st + t]); }
                else { for (int t = 1; t < len; t += 2) K->set(r[st + t]); }
            }
        }
    }
    return M;
}

static bool dfs(Inst& I, int j, Bits U, int c) {
    nodes++;
    int M = matchK(I, U, nullptr, 0, nullptr);
    if (c + M >= I.n) { // factible ya
        vector<pair<int,int>> ed; matchK(I, U, nullptr, 0, &ed);
        for (auto& e : ed) I.sol.push_back(e);
        return true;
    }
    int nl = (int)I.levels.size();
    if (j >= nl) return false;
    // cota simple
    int avail = 0;
    for (int jj = j; jj < nl; jj++) {
        if (U.get(pid[I.levels[jj]])) continue;
        for (const auto& e : I.cand[jj]) if (!e.s.inter(U)) { avail++; break; }
    }
    if (c + M + avail < I.n) return false;
    if (USE_VC) {
        int best = 1 << 30;
        for (int var = 0; var < 2; var++) {
            Bits K; int MK = matchK(I, U, &K, var, nullptr);
            int cnt = 0;
            for (int jj = j; jj < nl; jj++) {
                if (U.get(pid[I.levels[jj]])) continue;
                for (const auto& e : I.cand[jj]) if (!e.s.inter(U) && !e.s.inter(K)) { cnt++; break; }
            }
            best = min(best, c + MK + cnt);
        }
        if (best < I.n) return false;
    }
    int q = I.levels[j];
    if (U.get(pid[q])) return dfs(I, j + 1, U, c);
    vector<int> comp;
    for (int k = 0; k < (int)I.cand[j].size(); k++) if (!I.cand[j][k].s.inter(U)) comp.push_back(k);
    if (comp.empty()) return dfs(I, j + 1, U, c);
    if (USE_DOM) {
        Bits R; R.clear();
        vector<pair<int,int>> ed; matchK(I, U, nullptr, 0, nullptr);
        // primos en aristas de G_d − U
        for (const auto& r : I.runs) {
            int L = (int)r.size();
            for (int t = 0; t + 1 < L; t++) if (!U.get(r[t]) && !U.get(r[t + 1])) { R.set(r[t]); R.set(r[t + 1]); }
        }
        for (int jj = j + 1; jj < nl; jj++) for (const auto& e : I.cand[jj]) if (!e.s.inter(U)) R.orr(e.s);
        // intersecciones con R
        vector<Bits> S(comp.size());
        int freeIdx = -1;
        for (size_t a = 0; a < comp.size(); a++) {
            for (int k = 0; k < W; k++) S[a].w[k] = I.cand[j][comp[a]].s.w[k] & R.w[k];
            bool empty = true; for (int k = 0; k < W; k++) if (S[a].w[k]) empty = false;
            if (empty && freeIdx < 0) freeIdx = (int)a;
        }
        if (freeIdx >= 0) {
            const auto& e = I.cand[j][comp[freeIdx]];
            Bits U2 = U; U2.orr(e.s);
            if (dfs(I, j + 1, U2, c + 1)) { I.sol.push_back({e.v, e.v + I.d}); return true; }
            return false;
        }
        vector<int> keep;
        for (size_t a = 0; a < comp.size(); a++) {
            bool dominated = false;
            for (size_t b = 0; b < comp.size() && !dominated; b++) {
                if (a == b) continue;
                bool sub = true, eq = true; // S[b] ⊆ S[a]?
                for (int k = 0; k < W; k++) { if (S[b].w[k] & ~S[a].w[k]) sub = false; if (S[b].w[k] != S[a].w[k]) eq = false; }
                if (sub && (!eq || b < a)) dominated = true;
            }
            if (!dominated) keep.push_back(comp[a]);
        }
        comp.swap(keep);
    }
    for (int k : comp) {
        const auto& e = I.cand[j][k];
        Bits U2 = U; U2.orr(e.s);
        if (dfs(I, j + 1, U2, c + 1)) { I.sol.push_back({e.v, e.v + I.d}); return true; }
    }
    return dfs(I, j + 1, U, c);
}

static void build(Inst& I) {
    int y = I.y, d = I.d;
    I.levels.clear(); I.runs.clear(); I.cand.clear(); I.sol.clear();
    for (int q : primes) { if (q * q > y) break; if (d % q != 0) I.levels.push_back(q); }
    vector<int> lev(MAXY + 1, -1);
    for (int k = 0; k < (int)I.levels.size(); k++) lev[I.levels[k]] = k;
    I.cand.assign(I.levels.size(), {});
    // tramos de G_d
    for (int p : primes) {
        if (p > y) break;
        if (d % p == 0) continue;
        if (p - d >= 3 && isP[p - d]) continue; // no es inicio de tramo
        vector<int> r;
        for (int t = p; t <= y && isP[t]; t += d) r.push_back(pid[t]);
        I.runs.push_back(r);
    }
    for (int v = 3; v + d <= y; v += 2) {
        int w = v + d;
        if (gcdi(v, d) != 1) continue;
        if (isP[v] && isP[w]) continue;
        Inst::Cand c; c.v = v; c.s.clear();
        int mn = 1 << 30;
        for (int p : fac[v]) { c.s.set(pid[p]); c.sl.push_back(p); mn = min(mn, p); }
        for (int p : fac[w]) { c.s.set(pid[p]); c.sl.push_back(p); mn = min(mn, p); }
        if (mn > MAXY || lev[mn] < 0) { fprintf(stderr, "ERROR nivel y=%d d=%d v=%d\n", y, d, v); exit(2); }
        I.cand[lev[mn]].push_back(c);
    }
}

// ¿existe solución con n pares y todos los números ≤ y para este d?
static bool decide_d(int y, int d, int n, vector<pair<int,int>>* sol) {
    Inst I; I.y = y; I.d = d; I.n = n;
    build(I);
    Bits U; U.clear();
    bool r = dfs(I, 0, U, 0);
    if (r && sol) *sol = I.sol;
    return r;
}

static bool coprime_check(const vector<pair<int,int>>& s, int y, int d, int n) {
    if ((int)s.size() < n) return false;
    vector<int> nums;
    for (auto& e : s) { if (e.second - e.first != d || e.first < 2 || e.second > y) return false; nums.push_back(e.first); nums.push_back(e.second); }
    for (size_t a = 0; a < nums.size(); a++) for (size_t b = a + 1; b < nums.size(); b++) if (gcdi(nums[a], nums[b]) != 1) return false;
    return true;
}

// T_2(y) >= n ?  (n >= 2). Devuelve d de la primera solución o 0.
static int decide(int y, int n, long long* nd, vector<pair<int,int>>* solOut) {
    for (int d = 2; d + 3 <= y; d += 2) {
        vector<pair<int,int>> sol;
        long long before = nodes;
        bool r = decide_d(y, d, n, &sol);
        if (nd) *nd += nodes - before;
        if (r) {
            if (!coprime_check(sol, y, d, n)) { fprintf(stderr, "ERROR solucion invalida y=%d d=%d\n", y, d); exit(3); }
            if (solOut) *solOut = sol;
            return d;
        }
    }
    return 0;
}

// óptimo por d (para controles): mayor n con decide_d cierto
static int opt_d(int y, int d) {
    int n = 1; // n=1 siempre posible si hay algún par; aquí sólo n>=2 importa
    while (decide_d(y, d, n + 1, nullptr)) n++;
    return n;
}

int main(int argc, char** argv) {
    sieve();
    if (argc < 2) { fprintf(stderr, "uso\n"); return 1; }
    string mode = argv[1];
    for (int a = 2; a < argc; a++) {
        if (!strcmp(argv[a], "--nodom")) USE_DOM = false;
        if (!strcmp(argv[a], "--novc")) USE_VC = false;
    }
    if (mode == "check") {
        // lee pares "n L" de stdin; para cada uno: T_2(L-1) < n y T_2(L) >= n
        int n, L; int bad = 0;
        while (scanf("%d %d", &n, &L) == 2) {
            long long nd1 = 0, nd2 = 0;
            vector<pair<int,int>> sol;
            int dlow = decide(L - 1, n, &nd1, nullptr);
            int dhigh = decide(L, n, &nd2, &sol);
            printf("n=%d L=%d  T2(L-1)>=n:%s (nodos %lld)  T2(L)>=n:%s d=%d (nodos %lld)\n", n, L,
                   dlow ? "SI" : "no", nd1, dhigh ? "SI" : "no", dhigh, nd2);
            if (dlow || !dhigh) { bad++; printf("  DISCREPANCIA en n=%d (dlow=%d)\n", n, dlow); }
            fflush(stdout);
        }
        printf("FIN discrepancias=%d nodos_totales=%lld\n", bad, nodes);
    } else if (mode == "sweep") {
        // T_2(y) para y = 3..Y, usando T_2(y) <= T_2(y-1)+1
        int Y = atoi(argv[2]);
        int cur = 1; // T_2(3)=... para y<11 el valor es 1 (o 0 si y<5); sólo registramos saltos n>=2
        for (int y = 5; y <= Y; y++) {
            vector<pair<int,int>> sol;
            int dd = decide(y, cur + 1, nullptr, &sol);
            if (dd) {
                cur++;
                printf("L_%d = %d  d=%d  V=", cur, y, dd);
                vector<int> V; for (auto& e : sol) V.push_back(e.first);
                sort(V.begin(), V.end());
                for (size_t k = 0; k < (size_t)cur; k++) printf("%d%s", V[k], k + 1 < (size_t)cur ? "," : "");
                printf("\n"); fflush(stdout);
                y--; // re-probar el mismo y para cur+1 (por si dos umbrales coinciden)
            }
        }
        printf("FIN T2(%d)=%d nodos=%lld\n", Y, cur, nodes);
    } else if (mode == "optd") {
        int y = atoi(argv[2]), d = atoi(argv[3]);
        printf("%d\n", opt_d(y, d));
    } else if (mode == "t2") {
        // T_2(y) exacto (n>=2) para y dados
        for (int a = 2; a < argc; a++) {
            if (argv[a][0] == '-') continue;
            int y = atoi(argv[a]);
            int best = 1;
            for (int d = 2; d + 3 <= y; d += 2) { int o = opt_d(y, d); best = max(best, o); }
            printf("T2(%d)=%d\n", y, best);
        }
    } else if (mode == "randopt") {
        // imprime opt_d para pares (y,d) leídos de stdin
        int y, d;
        while (scanf("%d %d", &y, &d) == 2) printf("%d %d %d\n", y, d, opt_d(y, d));
    }
    return 0;
}
