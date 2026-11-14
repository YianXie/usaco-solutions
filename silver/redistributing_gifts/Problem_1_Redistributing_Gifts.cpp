#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> graph;

bool dfs(const int& node, vector<bool>& visited, const int& target)
{
    if (node == target) {
        return true;
    }
    visited[node] = true;
    for (const int& i : graph[node]) {
        if (!visited[i]) {
            if (dfs(i, visited, target)) {
                return true;
            }
        }
    }
    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    vector<vector<int>> cows(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> cows[i][j];
        }
    }

    graph.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (cows[i][j] == i) {
                graph[i].push_back(i);
                break;
            }
            graph[i].push_back(cows[i][j]);
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (const int& gift : graph[i]) {
            vector<bool> visited(n + 1, false);
            if (dfs(gift, visited, i)) {
                cout << gift << "\n";
                break;
            }
        }
    }

    return 0;
}