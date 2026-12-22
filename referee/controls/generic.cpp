// arb-432 control: óptimo por (y,d) con clique máximo genérico, sin reducciones
// (todo v en [2,y-d], gcd directos). Lee pares "y d" de stdin, imprime "y d opt".
#include <cstdio>
#include <vector>
#include <cstdint>
#include <algorithm>
using namespace std;
static int gcdi(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static int N; static vector<vector<uint64_t>> A; static int best;
static int WW;
static void expand(vector<int>& P, int R) {
    // cota por coloreado voraz
    if (P.empty()) { best = max(best, R); return; }
    // colorear
    vector<int> order, col;
    {
        vector<int> rest = P; int c = 0;
        while (!rest.empty()) {
            c++; vector<int> nxt; vector<int> cls;
            for (int v : rest) {
                bool ok = true; for (int u : cls) if ((A[v][u >> 6] >> (u & 63)) & 1) { ok = false; break; }
                if (ok) { cls.push_back(v); order.push_back(v); col.push_back(c); } else nxt.push_back(v);
            }
            rest.swap(nxt);
        }
    }
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        if (R + col[i] <= best) return;
        int v = order[i];
        vector<int> NP;
        for (int k = 0; k < i; k++) { int u = order[k]; if ((A[v][u >> 6] >> (u & 63)) & 1) NP.push_back(u); }
        expand(NP, R + 1);
    }
}
int main() {
    int y, d;
    while (scanf("%d %d", &y, &d) == 2) {
        vector<int> vs;
        for (int v = 2; v + d <= y; v++) if (gcdi(v, v + d) == 1) vs.push_back(v);
        N = vs.size(); WW = (N + 63) / 64 + 1;
        A.assign(N, vector<uint64_t>(WW, 0));
        for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
            int a = vs[i], b = vs[j];
            if (gcdi(a, b) == 1 && gcdi(a, b + d) == 1 && gcdi(a + d, b) == 1 && gcdi(a + d, b + d) == 1 && a + d != b) {
                A[i][j >> 6] |= 1ULL << (j & 63); A[j][i >> 6] |= 1ULL << (i & 63);
            }
        }
        best = 0; vector<int> P(N); for (int i = 0; i < N; i++) P[i] = i;
        expand(P, 0);
        printf("%d %d %d\n", y, d, best); fflush(stdout);
    }
}
