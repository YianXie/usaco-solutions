#include <bits/stdc++.h>
using namespace std;

vector<int> graph;
vector<set<int>> visitedLocations;
vector<int> nodeCmp;
vector<set<int>> cmpLocations;

void dfs(const int& node, vector<bool>& visited)
{
    visited[node] = true;
    nodeCmp[node] = cmpLocations.size() - 1;
    cmpLocations.back().insert(visitedLocations[node].begin(), visitedLocations[node].end());
    if (!visited[graph[node]]) {
        dfs(graph[node], visited);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> cows(n + 1);
    for (int i = 1; i <= n; ++i) {
        cows[i] = i;
    }

    visitedLocations.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        visitedLocations[i].insert(i);
    }
    for (int i = 0; i < k; ++i) {
        int a, b;
        cin >> a >> b;
        visitedLocations[cows[a]].insert(b);
        visitedLocations[cows[b]].insert(a);
        swap(cows[a], cows[b]);
    }

    graph.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        graph[cows[i]] = i;
    }

    nodeCmp.resize(n + 1);
    vector<bool> visited(n + 1, false);
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            cmpLocations.push_back({ });
            dfs(i, visited);
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << cmpLocations[nodeCmp[i]].size() << "\n";
    }

    return 0;
}