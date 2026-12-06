#include <bits/stdc++.h>
using namespace std;
using ll = long long;

string oct(string x) {
    int val = stoi(x);
    string res;
    while (val) {
        res += '0' + (val % 8);
        val /= 8;
    }
    reverse(res.begin(), res.end());
    return res.size() ? res : "0";
}
string bksp(string x) {
    x.pop_back();
    return x.size() ? x : "0";
}
string digit(string x, char dig) {
    if (x == "0")
        x = dig;
    else
        x += dig;
    return x;
}
string mul(string x, char dig) { return to_string(stoi(x) * (dig - '0')); }
string div(string x, char dig) { return to_string(stoi(x) / (dig - '0')); }
string replace(string x, char prv, char nxt) {
    for (char &c : x)
        if (c == prv)
            c = nxt;
    return x;
}

map<string, bool> seen;

string apply(string x, function<string(string)> &op) {
    string res = op(x);
    if (res.size() > 4)
        return x;
    return res;
}

void rec(string x, vector<function<string(string)>> &ops) {
    if (seen[x])
        return;
    seen[x] = 1;
    for (auto op : ops)
        rec(apply(x, op), ops);
}

int main() {
    freopen("in.txt", "r", stdin);
    string x = "0";
    vector<function<string(string)>> ops;
    ops.push_back([](string x) { return x; });
    while (!cin.eof()) {
        string s;
        cin >> s;
        if (s.substr(1, 3) == "oct")
            ops.push_back([](string x) { return oct(x); });
        if (s.substr(1, 4) == "bksp")
            ops.push_back([](string x) { return bksp(x); });
        if (s.size() == 3)
            ops.push_back([s](string x) { return digit(x, s[1]); });
        if (s[1] == '*')
            ops.push_back([s](string x) { return mul(x, s[2]); });
        if (s[1] == '/')
            ops.push_back([s](string x) { return div(x, s[2]); });
        if (s.substr(2, 2) == "->")
            ops.push_back([s](string x) { return replace(x, s[1], s[4]); });
    }

    rec(x, ops);

    int ans = 0;
    for (auto [k, v] : seen)
        ans += stoi(k);

    cout << ans << "\n";
}