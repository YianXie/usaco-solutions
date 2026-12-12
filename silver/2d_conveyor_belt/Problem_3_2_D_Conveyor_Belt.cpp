#include <bits/stdc++.h>
using namespace std;

struct Action {
    int r, c;
};

int n, q;
int ans;
vector<Action> actions;
vector<vector<char>> grid;
vector<vector<bool>> visited;

bool isPointingOut(int r, int c)
{
    if (grid[r][c] == '?') {
        return true;
    }
    if (r == 1 && grid[r][c] == 'U') {
        return true;
    }
    if (r == n && grid[r][c] == 'D') {
        return true;
    }
    if (c == 1 && grid[r][c] == 'L') {
        return true;
    }
    if (c == n && grid[r][c] == 'R') {
        return true;
    }
    return false;
}

void dfs(int r, int c)
{
    ans--;
    visited[r][c] = true;
    if (r + 1 <= n && !visited[r + 1][c] && (grid[r + 1][c] == '?' || grid[r + 1][c] == 'U')) {
        dfs(r + 1, c);
    }
    if (r - 1 >= 1 && !visited[r - 1][c] && (grid[r - 1][c] == '?' || grid[r - 1][c] == 'D')) {
        dfs(r - 1, c);
    }
    if (c + 1 <= n && !visited[r][c + 1] && (grid[r][c + 1] == '?' || grid[r][c + 1] == 'L')) {
        dfs(r, c + 1);
    }
    if (c - 1 >= 1 && !visited[r][c - 1] && (grid[r][c - 1] == '?' || grid[r][c - 1] == 'R')) {
        dfs(r, c - 1);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;

    grid.resize(n + 1);
    fill(grid.begin(), grid.end(), vector<char>(n + 1, '?'));

    actions.resize(q);
    for (int i = 0; i < q; ++i) {
        int r, c;
        char t;
        cin >> r >> c >> t;
        grid[r][c] = t;
        actions[i] = { r, c };
    }

    ans = n * n;
    visited.resize(n + 1);
    fill(visited.begin(), visited.end(), vector<bool>(n + 1, false));
    for (int r = 1; r <= n; ++r) {
        if (r == 1 || r == n) {
            for (int c = 1; c <= n; ++c) {
                if (!visited[r][c] && isPointingOut(r, c)) {
                    dfs(r, c);
                }
            }
        } else {
            for (int c : { 1, n }) {
                if (!visited[r][c] && isPointingOut(r, c)) {
                    dfs(r, c);
                }
            }
        }
    }

    vector<int> answers(q);
    for (int i = q - 1; i >= 0; --i) {
        answers[i] = ans;
        Action action = actions[i];
        int r = action.r, c = action.c;
        grid[r][c] = '?';
        if (
            (r + 1 == n + 1 || visited[r + 1][c]) || (r - 1 == 0 || visited[r - 1][c]) || (c + 1 == n + 1 || visited[r][c + 1]) || (c - 1 == 0 || visited[r][c - 1])) {
            if (!visited[r][c]) {
                dfs(r, c);
            }
        }
    }

    for (int ans : answers) {
        cout << ans << "\n";
    }

    return 0;
}