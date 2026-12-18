#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool eq(string &s, string t) {
    for (int i = 0; i < min(s.size(), t.size()); i++) {
        if (s[i] != '?' && t[i] != '?' && s[i] != t[i])
            return 0;
        if (t[i] != '?')
            s[i] = t[i];
    }
    return 1;
}

int main() {
    freopen("in.txt", "r", stdin);
    int tot = 0;
    string s;
    while (!cin.eof()) {
        string ss;
        cin >> ss;
        s += ss;
    }
    int n = s.size();
    int ans = n;
    for (int len = 1; len <= n; len++) {
        bool ok = 1;
        string instr = s.substr(0, len);
        for (int i = 0; i < s.size(); i += len) {
            ok &= eq(instr, s.substr(i, i + len));
        }
        if (ok) {
            ans = len;
            break;
        }
    }
    tot += ans;
    cout << tot << "\n";
}