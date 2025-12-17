#include <iostream>
using namespace std;

const int MAXN = 200005;
const int MAXE = 2 * MAXN; // چون گراف دو طرفه است


int head[MAXN];
int to[MAXE];
int nxt[MAXE];
long long weight[MAXE];
int edge_cnt = 0;

long long total_weight = 0;
long long max_dist = 0;
int far_node = 0;

void add_edge(int u, int v, long long c) {
    to[edge_cnt] = v; //مقصدیال
    weight[edge_cnt] = c; // وزن یال
    nxt[edge_cnt] = head[u]; 
    head[u] = edge_cnt; //اولین گره جدید
    edge_cnt++;
}

void dfs(int node, int parent, long long dist) {
    if (dist > max_dist) {
        max_dist = dist;
        far_node = node;
    }

    int i = head[node];
    while (i != -1) {
        int neighbor = to[i];
        if (neighbor != parent) {
            dfs(neighbor, node, dist + weight[i]);
        }
        i = nxt[i];
    }
}

int main() {

    int n;
    cin >> n;

    
    for (int i = 0; i < n; i++) {
        head[i] = -1;
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        long long t;
        cin >> u >> v >> t;
        u--; v--; 
        add_edge(u, v, t);
        add_edge(v, u, t);
        total_weight += t;
    }

    // برای پیدا کردن یک انتهای قطر
    dfs(0, -1, 0);

    //  برای به دست آوردن طول قطر
    max_dist = 0;
    dfs(far_node, -1, 0);

    long long result = 2 * total_weight - max_dist;
    cout << result << '\n';

    return 0;
}