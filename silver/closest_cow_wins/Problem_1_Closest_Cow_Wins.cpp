#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Grass {
    int p, t;
};

bool operator<(const Grass& a, const Grass& b)
{
    return a.p < b.p;
}

bool operator<(int val, const Grass& el)
{
    return val < el.p;
}

bool operator<(const Grass& el, int val)
{
    return el.p < val;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, m, n;
    cin >> k >> m >> n;

    vector<Grass> grass(k);
    vector<ll> ps(k + 1);
    vector<int> fn(m);
    for (int i = 0; i < k; ++i) {
        int p, t;
        cin >> p >> t;
        grass[i] = { p, t };
    }
    sort(grass.begin(), grass.end());
    for (int i = 0; i < k; ++i) {
        ps[i + 1] = ps[i] + grass[i].t;
    }
    for (int i = 0; i < m; ++i) {
        cin >> fn[i];
    }
    sort(fn.begin(), fn.end());

    vector<ll> blocks;

    int idx = lower_bound(grass.begin(), grass.end(), fn.front()) - grass.begin() - 1;
    if (idx >= 0) {
        blocks.push_back(ps[idx + 1]);
    }

    for (int i = 0; i < m - 1; ++i) {
        int start = upper_bound(grass.begin(), grass.end(), fn[i]) - grass.begin();
        int stop = lower_bound(grass.begin(), grass.end(), fn[i + 1]) - grass.begin() - 1;
        if (stop >= start) {
            ll best = 0;
            int left = start, right = start;
            while (right <= stop) {
                while (2 * (grass[right].p - grass[left].p) >= fn[i + 1] - fn[i]) {
                    left++;
                }
                best = max(best, ps[right + 1] - ps[left]);
                right++;
            }
            blocks.push_back(best);
            blocks.push_back(ps[stop + 1] - ps[start] - best);
        }
    }

    idx = upper_bound(grass.begin(), grass.end(), fn.back()) - grass.begin();
    if (idx < k) {
        blocks.push_back(ps.back() - ps[idx]);
    }

    sort(blocks.begin(), blocks.end(), greater<>());
    ll ans = 0;
    for (int i = 0; i < min(n, (int)blocks.size()); ++i) {
        ans += blocks[i];
    }

    cout << ans << "\n";
    return 0;
}