#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);

    string s, foo;
    getline(cin, s);
    istringstream iss(s);
    iss >> foo;
    string seed;
    iss >> seed;
    getline(cin, s);
    iss.str(s);
    iss.clear();
    iss >> foo;
    iss >> foo;
    ll start;
    iss >> start;
    getline(cin, s);
    iss.str(s);
    iss.clear();
    iss >> foo;
    iss >> foo;
    int len;
    iss >> len;

    int init_size = seed.size();

    start += 100000000000000LL; // 1e14
    for (ll cur = start; cur <= start + len - 1; cur++) {
        ll x = cur;
        for (ll step = 2e7; step >= 0; step--) {
            if (init_size + step * (step + 1) / 2 < x) {
                // x generated at (step+1)-th step
                x = step + 1 + (init_size + (step + 1) * (step + 2) / 2 - x);
            }
        }
        cout << seed[x - 1];
    }
    cout << "\n";
}