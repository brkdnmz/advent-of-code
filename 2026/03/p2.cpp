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
    }
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++) {
            if (grid[i][j] == '#') {
                for (int prev_row = i - 1; prev_row >= 0; prev_row--) {
                    for (int prev_col = j; prev_col >= 0; prev_col--) {
                        int rdiff = i - prev_row, cdiff = j - prev_col;
                        array<int, 2> corners[] = {
                            {i, j},
                            {i - rdiff, j - cdiff},
                            {i + cdiff, j - rdiff},
                            {i - rdiff + cdiff, j - cdiff - rdiff},
                        };
                        bool ok = 1;
                        for (auto [r, c] : corners) {
                            ok &= r >= 0 && r < grid.size() && c >= 0 && c < grid[0].size() && grid[r][c] == '#';
                        }
                        cnt += ok;
                    }
                }
            }
        }
    }
    cout << cnt << "\n";
}