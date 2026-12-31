#include <bits/stdc++.h>
using namespace std;

vector<int> quotient1;
vector<int> quotient3;

bool isPrime(int num)
{
    for (int i = 2; i * i <= num; ++i) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

void solve()
{
    int n;
    cin >> n;

    string ans;
    int best = INT_MAX;
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        int turnsNeeded;
        if (a % 4 == 0 || a % 4 == 2) {
            turnsNeeded = a / 4 + 1;
        } else if (a % 4 == 1) {
            int idx = upper_bound(quotient1.begin(), quotient1.end(), a) - quotient1.begin() - 1;
            if (idx >= 0) {
                turnsNeeded = (a - quotient3[idx] - 2) / 4 + 1;
            } else {
                turnsNeeded = 1;
            }
        } else if (a % 4 == 3) {
            int idx = upper_bound(quotient3.begin(), quotient3.end(), a) - quotient3.begin() - 1;
            turnsNeeded = (a - quotient3[idx] - 2) / 4 + 1;
        }
        if (turnsNeeded < best) {
            best = turnsNeeded;
            if (a % 4 == 0) {
                ans = "Farmer Nhoj";
            } else {
                ans = "Farmer John";
            }
        }
    }

    cout << ans << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<bool> prime(5e6 + 5, true);
    for (int i = 2; i * i <= 5e6; ++i) {
        if (!prime[i]) {
            continue;
        }
        if (isPrime(i)) {
            for (int j = 2; j * i <= 5e6; ++j) {
                prime[j * i] = false;
            }
        }
    }

    for (int i = 3; i <= 5e6; ++i) {
        if (prime[i]) {
            if (i % 4 == 1) {
                quotient1.push_back(i);
            } else if (i % 4 == 3) {
                quotient3.push_back(i);
            }
        }
    }

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}