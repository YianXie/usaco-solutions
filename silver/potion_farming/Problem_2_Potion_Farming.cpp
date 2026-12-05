#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> tree;
vector<int> leaves;
vector<int> cnt;
vector<int> ans;
int numLeaves = 0;

void dfs(int curr, int parent)
{
    if (tree[curr].size() == 1 && parent != -1) {
        numLeaves++;
        leaves[curr] = 1;
    } else {
        for (int child : tree[curr]) {
            if (child != parent) {
                dfs(child, curr);
                leaves[curr] += leaves[child];
            }
        }
    }
}

void solve(int curr, int parent)
{
    if (tree[curr].size() == 1 && parent != -1) {
        ans[curr] = min(1, cnt[curr]);
    } else {
        int temp = 0;
        for (int child : tree[curr]) {
            if (child != parent) {
                solve(child, curr);
                temp += ans[child];
            }
        }
        ans[curr] = min(leaves[curr], cnt[curr] + temp);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> potions(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> potions[i];
    }

    tree.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    leaves.resize(N + 1);
    dfs(1, -1);

    cnt.resize(N + 1);
    for (int i = 1; i <= numLeaves; ++i) {
        cnt[potions[i]]++;
    }

    ans.resize(N + 1);
    solve(1, -1);

    cout << ans[1] << "\n";

    return 0;
}