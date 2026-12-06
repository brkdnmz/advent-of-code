#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);
    map<int, int> mp;
    while (!cin.eof()) {
        ll x;
        cin >> x;
        mp[x]++;
    }
    vector<array<int, 2>> a;
    for (auto [k, v] : mp)
        a.push_back({v, k});
    sort(a.rbegin(), a.rend());
    ll ans = 1;
    for (int i = 0; i < 3; i++)
        ans *= a[i][1];
    cout << ans << "\n";
}