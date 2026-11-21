#include <bits/stdc++.h>
using namespace std;

int n = 52;

int mapChar(char c)
{
    if (!isupper(static_cast<unsigned char>(c))) {
        return (c - 'a') + 26;
    }
    return c - 'A';
}

int dfs(const vector<int>& graph, const vector<int>& inDegree, int node, vector<bool>& visited, set<int>& currVisited)
{
    visited[node] = true;
    currVisited.insert(node);
    if (graph[node] == -1 || graph[node] == node) {
        return 0;
    }
    if (visited[graph[node]]) {
        if (currVisited.count(graph[node])) {
            bool entered = false;
            int v = graph[node];
            do {
                if (inDegree[v] > 1) {
                    entered = true;
                }
                v = graph[v];
            } while (v != graph[node]);
            return entered ? 1 : 2;
        }
        return 1;
    }
    return 1 + dfs(graph, inDegree, graph[node], visited, currVisited);
}

void solve()
{
    string input, output;
    cin >> input >> output;

    if (input == output) {
        cout << 0 << "\n";
        return;
    }

    set<int> outputChars;
    vector<int> graph(n, -1);
    for (int i = 0; i < input.size(); ++i) {
        outputChars.insert(mapChar(output[i]));
        if (graph[mapChar(input[i])] == -1) {
            graph[mapChar(input[i])] = mapChar(output[i]);
        } else if (graph[mapChar(input[i])] != mapChar(output[i])) {
            cout << -1 << "\n";
            return;
        }
    }
    if (outputChars.size() == n) {
        cout << -1 << "\n";
        return;
    }

    vector<int> inDegree(n);
    for (int i = 0; i < n; ++i) {
        if (graph[i] != -1 && graph[i] != i) {
            inDegree[graph[i]]++;
        }
    }

    int ans = 0;
    vector<bool> visited(n, false);
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            set<int> currVisited;
            ans += dfs(graph, inDegree, i, visited, currVisited);
        }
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