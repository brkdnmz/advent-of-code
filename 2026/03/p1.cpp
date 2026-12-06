#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);
    vector<string> grid;
    int cnt = 0;
    while (!cin.eof()) {
        string s;
        cin >> s;
        grid.push_back(s);
        int i = grid.size() - 1;
        for (int j = 0; j < s.size(); j++) {
            if (s[j] == '#') {
                for (int len = 2; len <= grid.size() && j - len + 1 >= 0; len++) {
                    cnt += grid[i][j - len + 1] == '#' && grid[i - len + 1][j] == '#' &&
                           grid[i - len + 1][j - len + 1] == '#';
                }
            }
        }
    }
    cout << cnt << "\n";
}