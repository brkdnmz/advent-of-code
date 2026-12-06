#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool eq(string s, string t) {
    for (int i = 0; i < min(s.size(), t.size()); i++) {
        if (s[i] != '?' && t[i] != '?' && s[i] != t[i])
            return 0;
    }
    return 1;
}

int main() {
    freopen("in.txt", "r", stdin);
    int tot = 0;
    while (!cin.eof()) {
        string s;
        cin >> s;
        int n = s.size();
        int ans = n;
        for (int len = 1; len <= n; len++) {
            bool ok = 1;
            for (int i = 0; i < s.size(); i += len) {
                for (int j = 0; j + len <= i; j += len)
                    ok &= eq(s.substr(i, i + len), s.substr(j, j + len));
            }
            if (ok) {
                ans = len;
                break;
            }
        }
        tot += ans;
    }
    cout << tot << "\n";
}