#include <bits/stdc++.h>
using namespace std;

int n, k, r;
map<pair<int, int>, set<pair<int, int>>> roads;
vector<pair<int, int>> cows;
vector<vector<bool>> visited;

bool dfs(pair<int, int> curr, pair<int, int> target)
{
    int x = curr.first, y = curr.second;
    visited[x][y] = true;

    if (curr == target) {
        return true;
    }

    if (x + 1 <= n && !visited[x + 1][y] && !roads[curr].count({ x + 1, y })) {
        if (dfs({ x + 1, y }, target)) {
            return true;
        }
    }
    if (x - 1 >= 1 && !visited[x - 1][y] && !roads[curr].count({ x - 1, y })) {
        if (dfs({ x - 1, y }, target)) {
            return true;
        }
    }
    if (y + 1 <= n && !visited[x][y + 1] && !roads[curr].count({ x, y + 1 })) {
        if (dfs({ x, y + 1 }, target)) {
            return true;
        }
    }
    if (y - 1 >= 1 && !visited[x][y - 1] && !roads[curr].count({ x, y - 1 })) {
        if (dfs({ x, y - 1 }, target)) {
            return true;
        }
    }

    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("countcross.in", "r", stdin);
    freopen("countcross.out", "w", stdout);

    cin >> n >> k >> r;

    for (int i = 0; i < r; ++i) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        roads[{ x1, y1 }].insert({ x2, y2 });
        roads[{ x2, y2 }].insert({ x1, y1 });
    }

    cows.resize(k);
    for (int i = 0; i < k; ++i) {
        int x, y;
        cin >> x >> y;
        cows[i] = { x, y };
    }

    visited.resize(n + 1);
    int ans = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
            fill(visited.begin(), visited.end(), vector<bool>(n + 1, false));
            ans += !dfs(cows[i], cows[j]);
        }
    }

    cout << ans << "\n";
    return 0;
}