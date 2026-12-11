#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    freopen("in.txt", "r", stdin);
    ll x = 2026;
    while (!cin.eof()) {
        string s;
        getline(cin, s);
        istringstream iss(s);
        string foo;
        iss >> foo;
        iss >> foo;
        string operand1;
        iss >> operand1;
        string op;
        iss >> op;
        string operand2;
        iss >> operand2;

        auto apply_op = [&]() {
            if (operand1 == "acc")
                x += stoll(operand2) * (op == "+" ? 1 : -1);
            else
                x = stoll(operand1) + x * (op == "+" ? 1 : -1);
        };

        if (!iss.eof()) { // if
            iss >> foo;
            iss >> foo;
            string ineq;
            iss >> ineq;
            string v;
            iss >> v;
            bool apply = ineq == ">" && x > stoll(v);
            apply |= ineq == "<" && x < stoll(v);
            if (apply)
                apply_op();
        } else {
            apply_op();
        }
    }
    cout << x << "\n";
}