#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 2005;

int n, k;
long long a[MAXN];
vector<int> adj[MAXN];
long long pow2[MAXN];

// 用于 BFS
int depth[MAXN];
int parent_node[MAXN];
int path[MAXN]; // path[depth] = node_id
vector<int> order; // BFS遍历顺序

void bfs(int start) {
    for (int i = 1; i <= n; ++i) {
        depth[i] = -1;
        parent_node[i] = 0;
    }
    order.clear();

    vector<int> q;
    q.push_back(start);
    depth[start] = 0;
    parent_node[start] = 0;

    for (size_t i = 0; i < q.size(); ++i) {
        int u = q[i];
        order.push_back(u);
        for (int v : adj[u]) {
            if (depth[v] == -1) {
                depth[v] = depth[u] + 1;
                parent_node[v] = u;
                q.push_back(v);
            }
        }
    }
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        adj[i].clear();
    }
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    long long ans = n; // 每个单元素集合都合法

    // 情况 1: k > 0 或 k 为负奇数，集合大小最大为 2
    if (k > 0 || (k < 0 && k % 2 != 0)) {
        for (int i = 1; i <= n; ++i) {
            bfs(i);
            for (int j = i + 1; j <= n; ++j) {
                if (abs(a[i] - a[j]) == depth[j] + k) {
                    ans = (ans + 1) % MOD;
                }
            }
        }
        cout << ans << "\n";
        return;
    }

    // 情况 2: k <= 0 且 k 为偶数
    int D = -k / 2;

    for (int x = 1; x <= n; ++x) {
        bfs(x);

        // 记录每个点可以作为附加点的数量
        vector<int> cnt(n + 1, 0);

        for (int y = 1; y <= n; ++y) {
            if (y == x) continue;
            // 满足相对于 x 的权值条件
            if (a[y] - a[x] == k + depth[y]) {
                // 去重：如果权值相同，只保留编号大于 x 的
                if (a[y] == a[x] && y < x) continue;

                // 找到距离为 D 的祖先
                if (depth[y] >= D) {
                    // 往上爬 D 步
                    int u = y;
                    for (int step = 0; step < D; ++step) {
                        u = parent_node[u];
                    }
                    cnt[u]++;
                }
            }
        }

        vector<long long> dp(n + 1, 0);

        // 逆序（按深度从大到小）遍历，进行树形 DP
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            long long ways = (pow2[cnt[u]] - 1 + MOD) % MOD;
            for (int v : adj[u]) {
                if (parent_node[v] == u) { // v 是 u 的儿子
                    ways = (ways + pow2[cnt[u]] * dp[v]) % MOD;
                }
            }
            dp[u] = ways;
        }

        // 累加 x 的所有儿子的 dp 值
        for (int v : adj[x]) {
            if (parent_node[v] == x) {
                ans = (ans + dp[v]) % MOD;
            }
        }
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // 预处理 2 的幂
    pow2[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
