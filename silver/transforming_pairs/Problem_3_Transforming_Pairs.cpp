#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
    ll a, b, c, d;
    cin >> a >> b >> c >> d;

    if (c < a || d < b) {
        cout << -1 << "\n";
        return;
    }
    if (a == c && b == d) {
        cout << 0 << "\n";
        return;
    }

    ll ans = 0;
    while (true) {
        if (c < a || d < b) {
            ans = -1;
            break;
        }

        if (c == a) {
            if ((d - b) % a == 0) {
                ans += (d - b) / a;
            } else {
                ans = -1;
            }
            break;
        }
        if (d == b) {
            if ((c - a) % b == 0) {
                ans += (c - a) / b;
            } else {
                ans = -1;
            }
            break;
        }

        if (c > d) {
            ans += c / d;
            c %= d;
        } else {
            ans += d / c;
            d %= c;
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