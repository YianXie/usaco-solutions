#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<bool>> lights;
map<pair<int, int>, vector<pair<int, int>>> toggles;
vector<vector<bool>> visited;

void dfs(pair<int, int> node)
{
    int row = node.first, col = node.second;

    visited[row][col] = true;

    for (auto pair : toggles[node]) {
        lights[pair.first][pair.second] = true;
        if (!visited[pair.first][pair.second]) {
            if (pair.first + 1 <= n && visited[pair.first + 1][pair.second]) {
                dfs(pair);
            } else if (pair.first - 1 >= 1 && visited[pair.first - 1][pair.second]) {
                dfs(pair);
            } else if (pair.second + 1 <= n && visited[pair.first][pair.second + 1]) {
                dfs(pair);
            } else if (pair.second - 1 >= 1 && visited[pair.first][pair.second - 1]) {
                dfs(pair);
            }
        }
    }

    if (row + 1 <= n && !visited[row + 1][col] && lights[row + 1][col]) {
        dfs({ row + 1, col });
    }
    if (row - 1 >= 1 && !visited[row - 1][col] && lights[row - 1][col]) {
        dfs({ row - 1, col });
    }
    if (col + 1 <= n && !visited[row][col + 1] && lights[row][col + 1]) {
        dfs({ row, col + 1 });
    }
    if (col - 1 >= 1 && !visited[row][col - 1] && lights[row][col - 1]) {
        dfs({ row, col - 1 });
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("lightson.in", "r", stdin);
    freopen("lightson.out", "w", stdout);

    cin >> n >> m;

    lights.resize(n + 1);
    fill(lights.begin(), lights.end(), vector<bool>(n + 1, false));
    lights[1][1] = true;

    while (m--) {
        int x, y, a, b;
        cin >> x >> y >> a >> b;
        toggles[{ x, y }].push_back({ a, b });
    }

    visited.resize(n + 1);
    fill(visited.begin(), visited.end(), vector<bool>(n + 1, false));

    dfs({ 1, 1 });

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            ans += lights[i][j];
        }
    }

    cout << ans << "\n";
    return 0;
}