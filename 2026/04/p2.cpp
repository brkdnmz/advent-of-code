#include <bits/stdc++.h>
using namespace std;
using ll = long long;

string oct(string x) {
    int val = stoi(x);
    string res;
    while (val) {
        res += val % 8;
        val /= 8;
    }
    return res;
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

int main() {
    freopen("in.txt", "r", stdin);
    string x = "0";
    vector<function<string(string)>> ops;
    while (!cin.eof()) {
        string s;
        cin >> s;
        if (s.substr(1, 3) == "oct")
            ops.push_back([](string x) { return oct(x); });
        if (s.substr(1, 4) == "bksp")
            ops.push_back([](string x) { return bksp(x); });
        if (s.size() == 3)
            ops.push_back([&](string x) { return digit(x, s[1]); });
        if (s[1] == '*')
            ops.push_back([&](string x) { return mul(x, s[1]); });
        if (s[1] == '/')
            ops.push_back([&](string x) { return div(x, s[1]); });
        if (s.substr(2, 2) == "->")
            ops.push_back([&](string x) { return replace(x, s[1], s[4]); });
    }

    ll ans = 0;
    for (auto op1 : ops) {
        for (auto op2 : ops) {
            for (auto op3 : ops) {
                string x;
                ans += stoi(op1(op2(op3(x))));
            }
        }
    }
    cout << ans << "\n";
}