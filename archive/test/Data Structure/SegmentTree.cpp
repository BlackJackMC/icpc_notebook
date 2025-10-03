#include <bits/stdc++.h>
#include "../../code/Data Structure/SegmentTree.cpp"

using namespace std;

using T = long long;
using U = long long;

segment_tree<T, U>
    count_tree(0LL, [](T left, T right)
               { return left + right; }, [](T curr, U new_value, int length)
               { return curr + new_value; }, [](T lazy, U new_value)
               { return new_value; });

vector<int> a;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;

    cin >> n >> q;

    count_tree.resize((int)1e9);
    a.resize(n + 1);

    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        count_tree.update(a[i], a[i], 1);
    }

    for (int i = 0; i < q; i++)
    {
        char c;
        int k, x;
        cin >> c >> k >> x;

        if (c == '?')
            cout << count_tree.get(k, x) << "\n";
        else
        {
            count_tree.update(a[k], a[k], -1);
            count_tree.update(x, x, 1);
            a[k] = x;
        }
    }
}