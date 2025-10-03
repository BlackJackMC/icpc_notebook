#include <bits/stdc++.h>
#include "../../code/Data Structure/dsu.cpp"
#define MAX 100005

using namespace std;
using ll = long long;

int N, Q, A, B;

void solve()
{
    dsu DSU(N);
    int cnt[2 * N + 1];
    memset(cnt, 0, sizeof(cnt));
    cnt[1] = N;
    priority_queue<int> major;
    priority_queue<int, vector<int>, greater<int>> minor;
    major.push(1);
    minor.push(1);
    for (int k = 0; k < Q; k++)
    {
        cin >> A >> B;
        int Ap = DSU.find(A), Bp = DSU.find(B);
        if (Ap != Bp)
        {
            cnt[DSU.sz[Ap]]--;
            cnt[DSU.sz[Bp]]--;
            cnt[DSU.sz[Ap] + DSU.sz[Bp]]++;
            major.push(DSU.sz[Ap] + DSU.sz[Bp]);
            minor.push(DSU.sz[Ap] + DSU.sz[Bp]);
            while (!cnt[minor.top()])
            {
                minor.pop();
            }
            DSU.merge(A, B);
        }
        cout << major.top() - minor.top();
        if (k != Q - 1)
            cout << endl;
    }
}

int main()
{
    cin >> N >> Q;
    solve();
}