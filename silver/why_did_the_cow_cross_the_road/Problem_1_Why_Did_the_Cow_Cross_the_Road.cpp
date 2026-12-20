#include <bits/stdc++.h>
using namespace std;

struct Cow {
    int start, end;
};

int c, n;
vector<Cow> cows;
multiset<int> chickens;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("helpcross.in", "r", stdin);
    freopen("helpcross.out", "w", stdout);

    cin >> c >> n;

    cows.resize(n);
    for (int i = 0; i < c; ++i) {
        int t;
        cin >> t;
        chickens.insert(t);
    }
    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        cows[i] = { a, b };
    }

    sort(cows.begin(), cows.end(), [](const Cow& a, const Cow& b) {
        return a.end < b.end;
    });

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        auto it = chickens.lower_bound(cows[i].start);
        if (it != chickens.end() && (*it) <= cows[i].end) {
            ans++;
            chickens.erase(it);
        }
    }

    cout << ans << "\n";
    return 0;
}