#include <bits/stdc++.h>
using namespace std;

int n, m;
int numWaypoints, numVisited;
pair<int, int> startWaypoint;
vector<vector<int>> grid;
vector<vector<bool>> waypoint;
vector<vector<bool>> visited;

void dfs(pair<int, int> node, int d)
{
    int row = node.first, col = node.second;

    visited[row][col] = true;

    if (waypoint[row][col]) {
        numVisited++;
    }

    if (row + 1 < m && !visited[row + 1][col] && abs(grid[row + 1][col] - grid[row][col]) <= d) {
        dfs({ row + 1, col }, d);
    }
    if (row - 1 >= 0 && !visited[row - 1][col] && abs(grid[row - 1][col] - grid[row][col]) <= d) {
        dfs({ row - 1, col }, d);
    }
    if (col + 1 < n && !visited[row][col + 1] && abs(grid[row][col + 1] - grid[row][col]) <= d) {
        dfs({ row, col + 1 }, d);
    }
    if (col - 1 >= 0 && !visited[row][col - 1] && abs(grid[row][col - 1] - grid[row][col]) <= d) {
        dfs({ row, col - 1 }, d);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("ccski.in", "r", stdin);
    freopen("ccski.out", "w", stdout);

    cin >> m >> n;

    grid.resize(m);
    for (int i = 0; i < m; ++i) {
        grid[i].resize(n);
        for (int j = 0; j < n; ++j) {
            cin >> grid[i][j];
        }
    }

    waypoint.resize(m);
    for (int i = 0; i < m; ++i) {
        waypoint[i].resize(n);
        for (int j = 0; j < n; ++j) {
            int temp;
            cin >> temp;
            if (temp) {
                numWaypoints++;
                startWaypoint = { i, j };
                waypoint[i][j] = true;
            }
        }
    }

    visited.resize(m);
    for (int i = 0; i < m; ++i) {
        visited[i].resize(n);
    }

    int low = 0, high = 1e9;
    while (low < high) {
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                visited[i][j] = false;
            }
        }

        int mid = low + (high - low) / 2;
        numVisited = 0;
        dfs(startWaypoint, mid);

        if (numVisited == numWaypoints) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    cout << low << "\n";
    return 0;
}