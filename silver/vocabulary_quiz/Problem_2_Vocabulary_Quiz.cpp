#include <bits/stdc++.h>
using namespace std;

vector<int> parent;
vector<vector<int>> tree;
vector<int> depths;
vector<int> cnt;

void dfs(int curr, int parent, int depth)
{
    depths[curr] = depth;
    if (tree[curr].size() == 1 && parent != -1) {
        cnt[curr] = 1;
    } else {
        for (int child : tree[curr]) {
            if (child != parent) {
                dfs(child, curr, depth + 1);
                cnt[curr] += cnt[child] >= 1;
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    parent.resize(N + 1);
    parent[0] = -1;
    tree.resize(N + 1);
    for (int i = 1; i <= N; ++i) {
        int p;
        cin >> p;
        parent[i] = p;
        tree[p].push_back(i);
        tree[i].push_back(p);
    }

    depths.resize(N + 1);
    cnt.resize(N + 1);
    dfs(0, -1, 0);

    int w;
    while (cin >> w) {
        int temp = parent[w];
        while (cnt[temp] <= 1 && temp != -1) {
            temp = parent[temp];
        }
        if (temp == -1) {
            cout << 0 << "\n";
        } else {
            cnt[temp]--;
            cout << depths[temp] + 1 << "\n";
        }
    }

    return 0;
}