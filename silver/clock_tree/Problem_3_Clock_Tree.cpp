#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> tree;

void dfs(int curr, int parent, vector<int>& clocks)
{
    for (int children : tree[curr]) {
        if (children != parent) {
            dfs(children, curr, clocks);
            clocks[curr] += (12 - clocks[children]) % 12;
            clocks[curr] %= 12;
            clocks[children] = 12;
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("clocktree.in", "r", stdin);
    freopen("clocktree.out", "w", stdout);

    int N;
    cin >> N;

    vector<int> clocks(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> clocks[i];
    }

    tree.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    int ans = 0;
    for (int i = 1; i <= N; ++i) {
        vector<int> clocksCopy(clocks);
        dfs(i, -1, clocksCopy);
        ans += clocksCopy[i] % 12 == 0 || clocksCopy[i] % 12 == 1;
    }

    cout << ans << "\n";
    return 0;
}