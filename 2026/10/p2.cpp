#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int solve(vector<string> &grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dist_to_s(n, vector<int>(m, 1e9));
    pair<int, vector<array<int, 2>>> init{};
    vector<array<int, 2>> fin;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '@')
                init.second.push_back({i, j});
            else if (grid[i][j] == 'S') {
                fin.push_back({i, j});
                dist_to_s[i][j] = 0;
                queue<array<int, 2>> q;
                q.push({i, j});
                while (q.size()) {
                    auto [i, j] = q.front();
                    q.pop();
                    for (int d = 0; d < 4; d++) {
                        int ni = i + dx[d], nj = j + dy[d];
                        if (grid[ni][nj] != '#' && dist_to_s[ni][nj] == 1e9) {
                            dist_to_s[ni][nj] = dist_to_s[i][j] + 1;
                            q.push({ni, nj});
                        }
                    }
                }
            }
        }
    }
    map<vector<array<int, 2>>, int> dist;
    dist[init.second] = 0;
    priority_queue<pair<int, vector<array<int, 2>>>> q;
    q.push(init);
    while (q.size()) {
        auto [foo, cur] = q.top();
        q.pop();
        if (cur == fin)
            break;
        for (int d = 0; d < 4; d++) {
            auto nxt = cur;
            int max_dist = 0;
            for (auto &[i, j] : nxt) {
                int ni = i + dx[d], nj = j + dy[d];
                if (grid[ni][nj] == '#')
                    ni = i, nj = j;
                i = ni, j = nj;
                max_dist = max(max_dist, dist_to_s[i][j]);
            }
            if (dist.count(nxt) && dist[nxt] <= dist[cur] + 1)
                continue;
            dist[nxt] = dist[cur] + 1;
            q.push({-(dist[nxt] + max_dist), nxt});
        }
    }
    cout << dist[fin] << endl;
    return dist[fin];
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