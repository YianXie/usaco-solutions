#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Rod {
    ll a;
    bool solved = false;
};

struct Energy {
    ll l, r;
};

struct Constraint {
    ll z;
    bool initialized = false;
};

struct Expression {
    int sign;
    ll constant;
};

bool ok;
bool foundUnknown;
ll unknown;
vector<Rod> rods;
vector<vector<int>> graph;
map<int, map<int, Constraint>> constraints;
vector<Expression> expressions;

void dfs(int node, vector<bool>& visited, vector<int>& newVisited, int prevNode)
{
    visited[node] = true;
    newVisited.push_back(node);
    if (prevNode != -1) {
        expressions[node] = { expressions[prevNode].sign * -1, constraints[node][prevNode].z - expressions[prevNode].constant };
    } else {
        expressions[node] = { 1, 0 };
    }
    if (rods[node].solved) {
        if (foundUnknown && unknown != (rods[node].a - expressions[node].constant) * expressions[node].sign) {
            ok = false;
        }
        foundUnknown = true;
        unknown = (rods[node].a - expressions[node].constant) * expressions[node].sign;
    }
    for (int child : graph[node]) {
        if (!visited[child]) {
            dfs(child, visited, newVisited, node);
        } else {
            if (expressions[node].sign == expressions[child].sign) {
                if ((constraints[node][child].z - (expressions[node].constant + expressions[child].constant)) % 2 != 0) {
                    ok = false;
                    break;
                }
                ll temp = expressions[node].sign * (constraints[node][child].z - (expressions[node].constant + expressions[child].constant)) / 2;
                if (foundUnknown && unknown != temp) {
                    ok = false;
                    break;
                }
                foundUnknown = true;
                unknown = temp;
            } else if ((expressions[node].constant + expressions[child].constant) != constraints[node][child].z) {
                ok = false;
                break;
            }
        }
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;

    // Reset global variables
    ok = true;
    foundUnknown = false;
    rods.clear();
    graph.clear();
    constraints.clear();
    expressions.clear();
    rods.resize(n);
    graph.resize(n);
    expressions.resize(n);

    vector<Energy> energies(n);
    for (int i = 0; i < n; ++i) {
        int l;
        cin >> l;
        energies[i].l = l;
    }
    for (int i = 0; i < n; ++i) {
        int r;
        cin >> r;
        energies[i].r = r;
    }

    for (int i = 0; i < m; ++i) {
        ll x, y, z;
        cin >> x >> y >> z;
        graph[x - 1].push_back(y - 1);
        graph[y - 1].push_back(x - 1);
        if (constraints[x - 1][y - 1].initialized && constraints[x - 1][y - 1].z != z) {
            ok = false;
        }
        constraints[x - 1][y - 1] = { z, true };
        constraints[y - 1][x - 1] = { z, true };

        // Check nodes where x == y
        if (x == y) {
            if (z % 2 != 0 || (rods[x - 1].solved && rods[x - 1].a != z / 2)) {
                ok = false;
            } else if (!rods[x - 1].solved) {
                rods[x - 1] = { z / 2, true };
            }
        }
    }
    if (!ok) {
        cout << "-1\n";
        return;
    }

    int ans = 0;

    vector<bool> visited(n);
    for (int node = 0; node < n; ++node) {
        if (graph[node].size() == 0) {
            // Handle nodes without constraints
            rods[node] = { energies[node].l, true };
        }
        if (!visited[node]) {
            vector<int> newVisited;
            dfs(node, visited, newVisited, -1);
            if (!ok) {
                cout << "-1\n";
                return;
            }
            if (foundUnknown) {
                for (int node : newVisited) {
                    rods[node] = { unknown * expressions[node].sign + expressions[node].constant, true };
                    ans += rods[node].a >= energies[node].l && rods[node].a <= energies[node].r;
                }
                foundUnknown = false;
            } else {
                vector<pair<ll, int>> ev;
                for (int v : newVisited) {
                    ll left, right;
                    if (expressions[v].sign == 1) {
                        left = energies[v].l - expressions[v].constant;
                        right = energies[v].r - expressions[v].constant;
                    } else {
                        left = expressions[v].constant - energies[v].r;
                        right = expressions[v].constant - energies[v].l;
                    }
                    ev.push_back({ left, +1 });
                    ev.push_back({ right + 1, -1 });
                }
                sort(ev.begin(), ev.end());
                int cur = 0, best = 0;
                for (auto [x, d] : ev) {
                    cur += d;
                    best = max(best, cur);
                }
                ans += best;
            }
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