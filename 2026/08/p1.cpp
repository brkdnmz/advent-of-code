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
    int start;
    iss >> start;
    getline(cin, s);
    iss.str(s);
    iss.clear();
    iss >> foo;
    iss >> foo;
    int len;
    iss >> len;

    for (int i = 0; seed.size() < start + len - 1; i++) {
        for (int j = 2 * i; j >= i; j--)
            seed += seed[j];
    }
    cout << seed.substr(start - 1, len) << "\n";
}