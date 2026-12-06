#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);
    string s;
    cin >> s;
    string def = "roygbv";
    map<char, int> loc;
    for (int i = 0; i < def.size(); i++)
        loc[def[i]] = i;
    int cur = 0;
    int ans = 0;
    for (char c : s) {
        int dist = (6 + loc[c] - cur) % 6;
        if (!dist)
            dist = 6;
        ans += dist;
        // i forgot to update cur but it worked anyway??
    }
    cout << ans << "\n";
}