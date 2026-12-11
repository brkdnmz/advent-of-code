#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Operation {
    bool negate;
    ll add;
    bool has_condition;
    function<bool(ll)> condition;
    bool cond_less;
    ll cond_val;
};

vector<Operation> ops;

int main() {
    freopen("in.txt", "r", stdin);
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

        Operation operation;
        operation.negate = operand2 == "acc";
        operation.add = stoll(operand1 == "acc" ? operand2 : operand1);
        operation.has_condition = false;
        if (!iss.eof()) { // if
            iss >> foo;
            iss >> foo;
            string ineq;
            iss >> ineq;
            string v_str;
            iss >> v_str;
            ll v = stoll(v_str);
            operation.has_condition = true;
            operation.cond_less = ineq == "<";
            operation.condition = [ineq, v](ll x) { return ineq == "<" ? x < v : x > v; };
            operation.cond_val = v;
        }

        ops.push_back(operation);
    }

    const int STEPS = ops.size();
    vector<array<ll, 2>> ranges;
    ranges.push_back({2026, 2026});
    for (int i = ops.size() - 1; i + STEPS >= ops.size() && i >= 0; i--) {
        auto &op = ops[i];
        vector<array<ll, 2>> nranges;
        for (auto [l, r] : ranges) {
            ll nl = l, nr = r;
            if (!op.negate)
                nl -= op.add, nr -= op.add;
            else {
                nl = op.add - l;
                nr = op.add - r;
                if (nl > nr)
                    swap(nl, nr);
            }
            if (!op.has_condition) {
                nranges.push_back({nl, nr});
            } else {
                if (op.cond_less) { // < X
                    // those non-satisfying
                    if (r >= op.cond_val)
                        nranges.push_back({max(l, op.cond_val), r});

                    // those satisfying
                    if (nl < op.cond_val)
                        nranges.push_back({nl, min(nr, op.cond_val - 1)});
                } else { // > X
                    // those non-satisfying
                    if (l <= op.cond_val)
                        nranges.push_back({l, min(r, op.cond_val)});

                    // those satisfying
                    if (nr > op.cond_val)
                        nranges.push_back({max(nl, op.cond_val + 1), nr});
                }
            }
        }

        ranges = nranges;

        sort(ranges.begin(), ranges.end());

        vector<array<ll, 2>> fixed_ranges;
        auto [cl, cr] = ranges[0];
        for (auto [l, r] : ranges) {
            if (cr == l - 1) {
                // i think it's because of the input that this part makes it work fast, no?..
                cr = max(cr, r);
            } else if (cr < l) {
                fixed_ranges.push_back({cl, cr});
                cl = l, cr = r;
            } else {
                // this is unreachable, nice explanation: https://www.reddit.com/r/adventofcode/s/GpoU93bRDT
                cr = max(cr, r);
            }
        }
        fixed_ranges.push_back({cl, cr});
        ranges = fixed_ranges;
    }
    ll ans = 0;
    for (auto [l, r] : ranges)
        ans += r - l + 1;
    cout << ans << "\n";
}