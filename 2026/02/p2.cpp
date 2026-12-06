#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);
    string s;
    cin >> s;
    string def = "roygbv";
    string max_sorted = "rvbgyo";
    map<char, int> loc;
    for (int i = 0; i < def.size(); i++)
        loc[def[i]] = i;
    sort(s.begin(), s.end(), [&](char a, char b) { return max_sorted.find(a) < max_sorted.find(b); });
    int cur = 0;
    int ans = 0;
    for (char c : s) {
        int dist = (6 + loc[c] - cur) % 6;
        if (!dist)
            dist = 6;
        ans += dist;
        cur = loc[c];
    }
    cout << ans << "\n";
}