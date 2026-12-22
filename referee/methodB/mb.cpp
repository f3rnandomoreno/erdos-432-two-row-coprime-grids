// arb-432, método B (segundo decisor propio, formulación distinta del método A).
//
// Para d par fijo, los números admisibles son los impares m en [3,y] con gcd(m,d)=1.
// H_d = bosque de caminos m — m+d sobre los admisibles (cada clase de residuos mod d
// es un camino completo). Una solución es un emparejamiento de H_d cuyos vértices son
// coprimos dos a dos.  Sea X el conjunto de compuestos usados: son coprimos dos a dos,
// luego tienen menores factores primos (≤ √y) distintos. Dado X, los vértices
// utilizables son A(X) = X ∪ {primos admisibles que no dividen a ningún elemento de X},
// y cualquier emparejamiento de H_d[A(X)] es una solución válida.  Así
//      opt(y,d) = max_X  ν(H_d[A(X)])
// con X recorriendo los conjuntos de compuestos admisibles coprimos dos a dos.
// DFS por niveles q (primos impares q ≤ √y, q ∤ d, crecientes): en el nivel q se
// elige a lo sumo un compuesto c con menor factor primo q, coprimo con X.
// Cota: los compuestos "futuros" F (nivel ≥ actual, coprimos con X) se añaden como
// vértices especiales; ν' = máximo emparejamiento de H_d[A(X) ∪ F] que usa a lo sumo
// r vértices especiales (r = niveles restantes con algún candidato). Programación
// dinámica exacta sobre cada camino y convolución (max,+). Es cota superior porque
// para toda extensión X' ⊇ X válida, A(X') ⊆ A(X) ∪ F y |X' \ X| ≤ r.
// Sin reglas de dominancia.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXY = 3200;
static int lpf[MAXY + 1];
static vector<int> pf[MAXY + 1];
static long long nodes = 0;

static int g(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

struct Inst {
    int y, d, n;
    vector<int> lev;                // primos pequeños
    vector<vector<int>> chains;     // caminos de H_d
    vector<vector<int>> comp;       // compuestos por nivel
    vector<int> X;                  // compuestos elegidos
    vector<pair<int,int>> sol;
};

static int RMAX = 64;

// estado de m: 0 prohibido, 1 normal, 2 especial
static int status(const Inst& I, int m, int j) {
    // ¿m comparte primo con X?  (si m ∈ X → normal)
    for (int c : I.X) if (c == m) return 1;
    for (int c : I.X) if (g(c, m) != 1) return 0;
    if (lpf[m] == m) return 1;           // primo admisible coprimo con X
    // compuesto no elegido: especial si su nivel es ≥ j
    int q = lpf[m];
    int lj = -1;
    for (int k = 0; k < (int)I.lev.size(); k++) if (I.lev[k] == q) lj = k;
    if (lj < 0) { fprintf(stderr, "ERROR nivel\n"); exit(2); }
    return lj >= j ? 2 : 0;
}

static vector<int> stat_buf;

// devuelve tot[0..r]
static vector<int> bound(const Inst& I, int j, int r, vector<pair<int,int>>* match) {
    vector<int> tot(r + 1, 0);
    int base = 0;
    for (const auto& ch : I.chains) {
        int L = (int)ch.size();
        int i = 0;
        while (i < L) {
            while (i < L && stat_buf[ch[i]] == 0) i++;
            int st = i;
            bool hasS = false;
            while (i < L && stat_buf[ch[i]] != 0) { if (stat_buf[ch[i]] == 2) hasS = true; i++; }
            int len = i - st;
            if (len < 2) continue;
            if (!hasS || r == 0) {
                if (!hasS) {
                    base += len / 2;
                    if (match) for (int t = 0; t + 1 < len; t += 2) match->push_back({ch[st + t], ch[st + t + 1]});
                    continue;
                }
            }
            // DP con especiales
            vector<vector<int>> f(len + 1, vector<int>(r + 1, 0));
            for (int a = 2; a <= len; a++) {
                int s = (stat_buf[ch[st + a - 1]] == 2) + (stat_buf[ch[st + a - 2]] == 2);
                for (int k = 0; k <= r; k++) {
                    int v = f[a - 1][k];
                    if (k >= s) v = max(v, f[a - 2][k - s] + 1);
                    f[a][k] = v;
                }
            }
            vector<int> nt(r + 1, 0);
            for (int a = 0; a <= r; a++) for (int b = 0; a + b <= r; b++) nt[a + b] = max(nt[a + b], tot[a] + f[len][b]);
            tot = nt;
        }
    }
    for (int k = 0; k <= r; k++) tot[k] += base;
    return tot;
}

static void fill_status(const Inst& I, int j) {
    for (const auto& ch : I.chains) for (int m : ch) stat_buf[m] = status(I, m, j);
}

static bool dfs(Inst& I, int j) {
    nodes++;
    fill_status(I, j);
    int nl = (int)I.lev.size();
    // niveles restantes con algún candidato especial
    // Un compuesto sólo puede estar emparejado si tiene algún vecino (c±d) no prohibido;
    // el estado "prohibido" es monótono al descender en el árbol, así que un compuesto
    // sin vecinos útiles nunca se empareja y elegirlo está dominado por saltar el nivel.
    auto useful = [&](int c) {
        if (c - I.d >= 3 && stat_buf[c - I.d] != 0) return true;
        if (c + I.d <= I.y && stat_buf[c + I.d] != 0) return true;
        return false;
    };
    int r = 0;
    vector<int> avail(nl, 0);
    for (int k = j; k < nl; k++) {
        for (int c : I.comp[k]) if (stat_buf[c] == 2 && useful(c)) { avail[k] = 1; break; }
        r += avail[k];
    }
    vector<int> tot = bound(I, j, r, nullptr);
    if (tot[0] >= I.n) { // X actual ya basta
        vector<int> tmp = tot; vector<pair<int,int>> mt;
        // reconstrucción: sólo vértices normales
        for (const auto& ch : I.chains) for (int m : ch) if (stat_buf[m] == 2) stat_buf[m] = 0;
        bound(I, j, 0, &mt);
        I.sol = mt;
        return true;
    }
    if (tot[r] < I.n) return false;
    if (j >= nl) return false;
    if (!avail[j]) return dfs(I, j + 1);
    vector<int> cands;
    for (int c : I.comp[j]) if (stat_buf[c] == 2 && useful(c)) cands.push_back(c);
    for (int c : cands) {
        I.X.push_back(c);
        if (dfs(I, j + 1)) return true;
        I.X.pop_back();
    }
    return dfs(I, j + 1);
}

static bool decide_d(int y, int d, int n, vector<pair<int,int>>* sol) {
    Inst I; I.y = y; I.d = d; I.n = n;
    for (int q = 3; q * q <= y; q += 2) if (lpf[q] == q && d % q) I.lev.push_back(q);
    I.comp.assign(I.lev.size(), {});
    for (int m = 3; m <= y; m += 2) {
        if (g(m, d) != 1) continue;
        if (m - d < 3) { vector<int> ch; for (int t = m; t <= y; t += d) ch.push_back(t); I.chains.push_back(ch); }
        if (lpf[m] != m) {
            int k = -1; for (int a = 0; a < (int)I.lev.size(); a++) if (I.lev[a] == lpf[m]) k = a;
            if (k < 0) { fprintf(stderr, "ERROR compuesto sin nivel %d\n", m); exit(2); }
            I.comp[k].push_back(m);
        }
    }
    bool r = dfs(I, 0);
    if (r && sol) *sol = I.sol;
    return r;
}

static bool verify(const vector<pair<int,int>>& s, int y, int d, int n) {
    if ((int)s.size() < n) return false;
    vector<int> v;
    for (auto& e : s) { if (e.second != e.first + d || e.first < 2 || e.second > y) return false; v.push_back(e.first); v.push_back(e.second); }
    for (size_t a = 0; a < v.size(); a++) for (size_t b = a + 1; b < v.size(); b++) if (g(v[a], v[b]) != 1) return false;
    return true;
}

static int decide(int y, int n, vector<pair<int,int>>* sol) {
    for (int d = 2; d + 3 <= y; d += 2) {
        vector<pair<int,int>> s;
        if (decide_d(y, d, n, &s)) {
            if (!verify(s, y, d, n)) { fprintf(stderr, "ERROR solución inválida y=%d d=%d\n", y, d); exit(3); }
            if (sol) *sol = s;
            return d;
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    for (int m = 2; m <= MAXY; m++) if (!lpf[m]) for (int t = m; t <= MAXY; t += m) { if (!lpf[t]) lpf[t] = m; pf[t].push_back(m); }
    stat_buf.assign(MAXY + 1, 0);
    if (argc < 2) return 1;
    if (!strcmp(argv[1], "check")) {
        int n, L, bad = 0;
        while (scanf("%d %d", &n, &L) == 2) {
            long long n0 = nodes;
            int dl = decide(L - 1, n, nullptr);
            long long n1 = nodes;
            int dh = decide(L, n, nullptr);
            printf("n=%d L=%d T2(L-1)>=n:%s (nodos %lld) T2(L)>=n:%s d=%d (nodos %lld)\n", n, L, dl ? "SI" : "no", n1 - n0, dh ? "SI" : "no", dh, nodes - n1);
            if (dl || !dh) { bad++; printf("  DISCREPANCIA n=%d\n", n); }
            fflush(stdout);
        }
        printf("FIN discrepancias=%d nodos=%lld\n", bad, nodes);
    } else if (!strcmp(argv[1], "randopt")) {
        int y, d;
        while (scanf("%d %d", &y, &d) == 2) {
            int n = 1; while (decide_d(y, d, n + 1, nullptr)) n++;
            printf("%d %d %d\n", y, d, n);
        }
    }
    return 0;
}
