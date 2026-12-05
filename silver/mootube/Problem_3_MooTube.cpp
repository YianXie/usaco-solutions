#include <bits/stdc++.h>
using namespace std;

struct Node {
    int id, relevance;
};

vector<vector<Node>> tree;
int k, ans;

void dfs(int curr, int parent, int minRelevance)
{
    for (Node children : tree[curr]) {
        if (children.id != parent) {
            ans += min(minRelevance, children.relevance) >= k;
            dfs(children.id, curr, min(minRelevance, children.relevance));
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("mootube.in", "r", stdin);
    freopen("mootube.out", "w", stdout);

    int N, Q;
    cin >> N >> Q;

    tree.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int p, q, r;
        cin >> p >> q >> r;
        tree[p].push_back({ q, r });
        tree[q].push_back({ p, r });
    }

    while (Q--) {
        int v;
        cin >> k >> v;
        ans = 0;
        dfs(v, -1, INT_MAX);
        cout << ans << "\n";
    }

    return 0;
}