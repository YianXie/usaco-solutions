#include <bits/stdc++.h>
using namespace std;

struct Restriction {
    int l, r, t;
};

class SegmentTree {
private:
    int lens;
    vector<int> sgt;

    int combine(int x, int y)
    {
        return x + y;
    }

public:
    SegmentTree(int len)
    {
        lens = len;
        sgt.resize(4 * len, 0);
    }

    SegmentTree(int len, int val)
    {
        lens = len;
        sgt.resize(4 * len, val);
    }

    int get(int idx)
    {
        return sgt[idx + lens];
    }

    void set(int idx, int val)
    {
        idx += lens;
        sgt[idx] = val;

        while (idx != 1) {
            idx /= 2;
            sgt[idx] = combine(sgt[2 * idx], sgt[2 * idx + 1]);
        }
    }

    int query(int L, int R)
    {
        L += lens;
        R += lens;

        int ans = 0;
        while (L <= R) {
            if (L % 2 == 1) {
                ans = combine(ans, sgt[L]);
                L++;
            }

            if (R % 2 == 0) {
                ans = combine(ans, sgt[R]);
                R--;
            }

            L /= 2;
            R /= 2;
        }
        return ans;
    }
};

int n, k;
vector<int> trees;
vector<Restriction> restrictions;

bool check(int numTrees)
{
    SegmentTree st { n };
    for (const Restriction& restriction : restrictions) {
        int left = lower_bound(trees.begin(), trees.end(), restriction.l) - trees.begin();
        int right = upper_bound(trees.begin(), trees.end(), restriction.r) - trees.begin() - 1;
        if (left < n && right >= 0) {
            int numNeeded = restriction.t - st.query(left, right);
            int idx = right;
            while (numNeeded > 0) {
                if (numTrees <= 0) {
                    return false;
                }
                if (st.get(idx) == 0) {
                    st.set(idx, 1);
                    numNeeded--;
                    numTrees--;
                }
                idx--;
            }
        }
    }
    return true;
}

void solve()
{
    cin >> n >> k;

    trees.resize(n);
    restrictions.resize(k);
    for (int i = 0; i < n; ++i) {
        cin >> trees[i];
    }
    for (int i = 0; i < k; ++i) {
        int l, r, t;
        cin >> l >> r >> t;
        restrictions[i] = { l, r, t };
    }

    sort(trees.begin(), trees.end());
    sort(restrictions.begin(), restrictions.end(), [](const Restriction& a, const Restriction& b) {
        return a.r < b.r;
    });

    int low = 0, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (check(mid)) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    cout << n - low << "\n";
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