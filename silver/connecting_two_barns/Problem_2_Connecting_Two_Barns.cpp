#include <bits/stdc++.h>
using namespace std;

void dfs(const vector<vector<int>>& graph, const int& node, vector<bool>& visited, set<int>& connected)
{
    visited[node] = true;
    connected.insert(node);
    for (const int& i : graph[node]) {
        if (!visited[i]) {
            dfs(graph, i, visited, connected);
        }
    }
}

void dfs(const vector<vector<int>>& graph, const int& node, vector<bool>& visited, const set<int>& connected0, const set<int>& connectedN, int& closest0, int& closestN)
{
    visited[node] = true;
    auto it0 = connected0.upper_bound(node);
    auto itN = connectedN.upper_bound(node);
    if (it0 != connected0.end()) {
        closest0 = min(closest0, abs(*it0 - node));
    }
    if (it0 != connected0.begin()) {
        closest0 = min(closest0, abs(*prev(it0) - node));
    }
    if (itN != connectedN.end()) {
        closestN = min(closestN, abs(*itN - node));
    }
    if (itN != connectedN.begin()) {
        closestN = min(closestN, abs(*prev(itN) - node));
    }
    for (const int& i : graph[node]) {
        if (!visited[i]) {
            dfs(graph, i, visited, connected0, connectedN, closest0, closestN);
        }
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n + 1);
    for (int a = 0; a < m; ++a) {
        int i, j;
        cin >> i >> j;
        graph[i].push_back(j);
        graph[j].push_back(i);
    }

    vector<bool> visited(n + 1, false);
    set<int> connected0;
    dfs(graph, 1, visited, connected0);

    fill(visited.begin(), visited.end(), false);
    set<int> connectedN;
    dfs(graph, n, visited, connectedN);

    fill(visited.begin(), visited.end(), false);
    vector<pair<int, int>> cmpDistance;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            int closest0 = INT_MAX;
            int closestN = INT_MAX;
            dfs(graph, i, visited, connected0, connectedN, closest0, closestN);
            cmpDistance.push_back({ closest0, closestN });
        }
    }

    long long ans = LLONG_MAX;
    for (const auto& pair : cmpDistance) {
        ans = min(ans, 1LL * pair.first * pair.first + 1LL * pair.second * pair.second);
    }
    cout << ans << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}