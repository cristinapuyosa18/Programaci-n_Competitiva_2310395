#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pii = pair<int, int>;
using vii = vector<pii>;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) ((int)(x).size())
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)

// Heavy-Light Decomposition. El costo de cada arista se guarda en su
// nodo hijo, cada nodo apunta a su hijo pesado, formando cadenas y cada cadena ocupa posiciones
// contiguas en un arreglo, sobre el que armo un segment tree de maximos.
// Un camino a-b se parte en O(log n) tramos de cadena O(log^2 n) por query y 
// CHANGE es una actualizacion puntual en el segment tree

int N;
vi seg;

// pone el valor v en la posicion p
void actualizar(int p, int v) {
    p += N;
    seg[p] = v;
    for (p >>= 1; p >= 1; p >>= 1) {
        seg[p] = max(seg[2 * p], seg[2 * p + 1]);
    }
}

// maximo en el rango [l, r]
int consultar(int l, int r) {
    int res = 0;
    l += N;
    r += N + 1;
    while (l < r) {
        if (l & 1) res = max(res, seg[l++]);
        if (r & 1) res = max(res, seg[--r]);
        l >>= 1;
        r >>= 1;
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        N = n;

        // aristas numeradas desde 1
        vi ea(n + 1), eb(n + 1), ec(n + 1);

        // lista de adyacencia
        vector<vi> vecino(n + 1);
        vector<vi> costo(n + 1);
        rep(i, 1, n){
            cin >> ea[i] >> eb[i] >> ec[i];
            vecino[ea[i]].pb(eb[i]);
            costo[ea[i]].pb(ec[i]);
            vecino[eb[i]].pb(ea[i]);
            costo[eb[i]].pb(ec[i]);
        }

        vi padre(n + 1, 0);
        vi prof(n + 1, 0);
        vi costoPadre(n + 1, 0);
        vi tam(n + 1, 1);
        vi pesado(n + 1, 0);

        // BFS iterativo
        vi cola;
        cola.reserve(n);
        cola.pb(1);
        padre[1] = 0;
        rep (idx, 0, sz(cola)) {
            int u = cola[idx];

            rep (k, 0, sz(vecino[u])) {
                int v = vecino[u][k];
                if (v != padre[u]) {
                    padre[v] = u;
                    prof[v] = prof[u] + 1;
                    costoPadre[v] = costo[u][k];
                    cola.pb(v);
                }
            }
        }

        // tamaños de subarbol: recorro la cola al reves (hijos antes que padres)
        per (idx, 1, n) {
            int u = cola[idx];
            tam[padre[u]] += tam[u];
        }

        // hijo pesado de cada nodo
        per (idx, 1, n) {
            int u = cola[idx];
            int p = padre[u];
            if (pesado[p] == 0 || tam[u] > tam[pesado[p]]) {
                pesado[p] = u;
            }
        }

        // asigno cabeza de cadena y posicion en el arreglo
        vi cabeza(n + 1, 0), pos(n + 1, 0);
        int actual = 0;
        rep (idx, 0, n) {
            int u = cola[idx];
            //u inicia una cadena si es la raiz o no es hijo pesado de su padre
            if (u == 1 || pesado[padre[u]] != u) {
                for (int v = u; v != 0; v = pesado[v]) {
                    cabeza[v] = u;
                    pos[v] = actual++;
                }
            }
        }

        // construyo el segment tree
        seg.assign(2 * N + 2, 0);
        rep (v, 2, n+1) {
            seg[pos[v] + N] = costoPadre[v];
        }
        per (i, 1, N) {
            seg[i] = max(seg[2 * i], seg[2 * i + 1]);
        }

        string op;
        while (cin >> op) {
            if (op == "DONE") {
                break;
            } else if (op == "CHANGE") {
                int i, ti;
                cin >> i >> ti;
                // el hijo de la arista i es el que tiene como padre al otro extremo
                int hijo;
                if (padre[ea[i]] == eb[i]) {
                    hijo = ea[i];
                } else {
                    hijo = eb[i];
                }
                actualizar(pos[hijo], ti);
            } else if (op == "QUERY") {
                int a, b;
                cin >> a >> b;
                int mejor = 0;
                // mientras esten en cadenas distintas, subo la de cabeza mas profunda
                while (cabeza[a] != cabeza[b]) {
                    if (prof[cabeza[a]] < prof[cabeza[b]]) {
                        swap(a, b);
                    }
                    mejor = max(mejor, consultar(pos[cabeza[a]], pos[a]));
                    a = padre[cabeza[a]];
                }
                // tramo entre ambos sin el nodo mas alto
                if (a != b) {
                    if (prof[a] > prof[b]) {
                        swap(a, b);
                    }
                    mejor = max(mejor, consultar(pos[a] + 1, pos[b]));
                }
                cout << mejor << "\n";
            }
        }
    }
}
