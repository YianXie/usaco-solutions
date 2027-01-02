#include <bits/stdc++.h>
using namespace std;

struct Node {
    int r, d, s;
};

int n, m;
vector<vector<Node>> graph;
vector<int> layover;

vector<unordered_set<int>> visited;
vector<int> start;
vector<int> ans;

void dfs(int last, int idx, int time)
{
    if (last != -1) {
        visited[last].insert(idx);
    }

    int node = last == -1 ? 0 : graph[last][idx].d;
    ans[node] = min(ans[node], time);

    int stop = upper_bound(graph[node].begin(), graph[node].end(), time + (last == -1 ? 0 : layover[node]), [](int value, const Node& element) {
        return value > element.r;
    }) - graph[node].begin();
    for (int i = start[node]; i < stop; ++i) {
        start[node] = max(start[node], i + 1);
        if (time <= graph[node][i].r && !visited[node].count(i)) {
            dfs(node, i, graph[node][i].s);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    graph.resize(n);
    layover.resize(n);
    for (int i = 0; i < m; ++i) {
        int c, r, d, s;
        cin >> c >> r >> d >> s;
        graph[c - 1].push_back({ r, d - 1, s });
    }
    for (int i = 0; i < n; ++i) {
        cin >> layover[i];
    }
    for (int i = 0; i < n; ++i) {
        sort(graph[i].begin(), graph[i].end(), [](const Node& a, const Node& b) {
            return a.r > b.r;
        });
    }

    visited.resize(n);
    start.resize(n);
    ans.resize(n, INT_MAX);
    dfs(-1, -1, 0);

    for (int i : ans) {
        if (i == INT_MAX) {
            cout << -1 << "\n";
        } else {
            cout << i << "\n";
        }
    }

    return 0;
}