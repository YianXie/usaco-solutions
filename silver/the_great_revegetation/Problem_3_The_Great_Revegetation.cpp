#include <bits/stdc++.h>
using namespace std;

bool ok = true;

void dfs(const vector<vector<int>>& same, const vector<vector<int>>& diff, int node, vector<bool>& visited, vector<bool>& is1Vec, bool is1)
{
    visited[node] = true;
    is1Vec[node] = is1;
    for (int i : same[node]) {
        if (!visited[i]) {
            dfs(same, diff, i, visited, is1Vec, is1);
        } else {
            if (is1Vec[i] != is1) {
                ok = false;
                break;
            }
        }
    }
    for (int i : diff[node]) {
        if (!visited[i]) {
            dfs(same, diff, i, visited, is1Vec, !is1);
        } else {
            if (is1Vec[i] == is1) {
                ok = false;
                break;
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("revegetate.in", "r", stdin);
    freopen("revegetate.out", "w", stdout);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> same(n), diff(n);
    for (int i = 0; i < m; ++i) {
        char c;
        int p1, p2;
        cin >> c >> p1 >> p2;
        if (c == 'S') {
            same[p1 - 1].push_back(p2 - 1);
            same[p2 - 1].push_back(p1 - 1);
        } else {
            diff[p1 - 1].push_back(p2 - 1);
            diff[p2 - 1].push_back(p1 - 1);
        }
    }

    int cmpCnt = 0;
    vector<bool> visited(n);
    vector<bool> is1Vec(n);
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            dfs(same, diff, i, visited, is1Vec, true);
            cmpCnt++;
        }
        if (!ok) {
            cout << "0\n";
            return 0;
        }
    }

    cout << "1";
    for (int i = 0; i < cmpCnt; ++i) {
        cout << "0";
    }
    cout << "\n";

    return 0;
}