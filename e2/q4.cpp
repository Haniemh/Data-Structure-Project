#include <iostream>
using namespace std;

const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2];
int leaf_count[MAXN];
int edge_cnt = 0;



void add_edge(int u, int v) {
    to[edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

void dfs(int u, int parent) {
    int child_count = 0;
    int i = head[u];
    while (i != -1) {
        int v = to[i];
        if (v != parent) {
            dfs(v, u);
            leaf_count[u] += leaf_count[v];
            child_count++;
        }
        i = nxt[i];
    }
    if (child_count == 0) {
        leaf_count[u] = 1;
    }
}

int main() {
   

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        edge_cnt = 0;
        for (int i = 1; i <= n; ++i) {
            head[i] = -1;
            leaf_count[i] = 0;
        }

        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            add_edge(u, v);
            add_edge(v, u);
        }

        dfs(1, -1);

        int q;
        cin >> q;
        while (q--) {
            int x, y;
            cin >> x >> y;
            long long ans = 1LL * leaf_count[x] * leaf_count[y];
            cout << ans << '\n';
        }
    }

    return 0;
}