#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int solve(vector<string> &grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dist(n, vector<int>(m, 1e9));
    int tot = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != '@')
                continue;
            queue<array<int, 2>> q;
            q.push({i, j});
            dist[i][j] = 0;
            while (q.size()) {
                auto [i, j] = q.front();
                q.pop();
                if (grid[i][j] == 'S')
                    tot += dist[i][j];
                for (int d = 0; d < 4; d++) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (grid[ni][nj] != '#' && dist[ni][nj] == 1e9) {
                        dist[ni][nj] = dist[i][j] + 1;
                        q.push({ni, nj});
                    }
                }
            }
        }
    }
    return tot;
}

int main() {
    freopen("in.txt", "r", stdin);
    vector<string> grid;
    ll mult = 1;
    while (!cin.eof()) {
        string s;
        getline(cin, s);
        if (s != "") {
            grid.push_back(s);
        } else {
            mult *= solve(grid);
            grid.clear();
        }
    }
    mult *= solve(grid);
    cout << mult << "\n";
}