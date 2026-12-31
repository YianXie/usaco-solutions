#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
    int n, m;
    cin >> n >> m;

    vector<ll> arr(2 * n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[2 * i];
        arr[2 * i] %= m;
        arr[2 * i + 1] = arr[2 * i] + m;
    }
    sort(arr.begin(), arr.end());

    vector<ll> ps(2 * n + 1);
    for (int i = 0; i < 2 * n; ++i) {
        ps[i + 1] = ps[i] + arr[i];
    }

    ll best = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        int mediumIdx = i + (n + 1) / 2 - 1; // 1, 2, 3
        ll left = arr[mediumIdx] * ((n - 1) / 2) - (ps[mediumIdx] - ps[i]);
        ll right = ps[i + n] - ps[mediumIdx + 1] - arr[mediumIdx] * (n / 2);
        best = min(best, left + right);
        // cout << i << " " << left << " " << right << endl;
    }

    cout << best << "\n";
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