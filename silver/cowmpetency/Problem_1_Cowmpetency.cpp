#include <bits/stdc++.h>
using namespace std;

struct Mem {
    int a, h;
};

class SegmentTree {
private:
    int lens;
    vector<int> sgt;

    int combine(int x, int y)
    {
        return max(x, y);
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

void solve()
{
    int n, q, c;
    cin >> n >> q >> c;

    vector<bool> fixed(n);

    SegmentTree st { n };
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        st.set(i, x);
        fixed[i] = x > 0;
    }

    vector<Mem> mem(q);
    for (int i = 0; i < q; ++i) {
        int a, h;
        cin >> a >> h;
        mem[i] = { a - 1, h - 1 };
    }
    sort(mem.begin(), mem.end(), [](const Mem& a, const Mem& b) {
        if (a.h == b.h) {
            return a.a < b.a;
        }
        return a.h < b.h;
    });

    for (int i = 0; i < q; ++i) {
        Mem q = mem[i];
        int queryMax = max(1, st.query(0, q.a));
        int afterMax = max(1, st.query(q.a + 1, q.h - 1)); // in-case any value between a and h is already greater than a_max

        if (afterMax > queryMax) {
            bool ok = false;
            for (int j = q.a; j >= (i > 0 ? mem[i - 1].h : q.a); --j) {
                if (!fixed[j]) {
                    st.set(j, afterMax);
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                cout << -1 << "\n";
                return;
            }
        }

        if (fixed[q.h] && max(1, st.query(0, q.a)) >= st.get(q.h)) {
            cout << -1 << endl;
            return;
        }

        if (max(1, st.query(0, q.a)) >= c) {
            cout << -1 << "\n";
            return;
        }

        if (!fixed[q.h]) {
            st.set(q.h, max(1, st.query(0, q.a)) + 1);
        }
    }

    for (int i = 0; i < n; ++i) {
        if (st.get(i) == 0) {
            cout << 1;
        } else {
            cout << st.get(i);
        }
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("prob1_silver_jan24/2.in", "r", stdin);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}