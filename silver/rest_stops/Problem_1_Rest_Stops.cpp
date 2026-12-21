#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Stop {
    int loc, taste;
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("reststops.in", "r", stdin);
    freopen("reststops.out", "w", stdout);

    int l, n, rf, rb;
    cin >> l >> n >> rf >> rb;

    vector<Stop> stops(n);
    for (int i = 0; i < n; ++i) {
        int x, c;
        cin >> x >> c;
        stops[i] = { x, c };
    }
    sort(stops.begin(), stops.end(), [](const Stop& a, const Stop& b) {
        return b.taste < a.taste;
    });

    ll ans = 0, lastLoc = 0;
    for (int i = 0; i < n; ++i) {
        if (stops[i].loc > lastLoc) {
            ans += 1LL * stops[i].taste * ((stops[i].loc - lastLoc) * (rf - rb));
            lastLoc = stops[i].loc;
        }
    }

    cout << ans << "\n";
    return 0;
}