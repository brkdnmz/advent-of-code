#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);
    map<char, vector<string>> recursive;
    map<char, vector<string>> mundane;
    while (!cin.eof()) {
        string s;
        getline(cin, s);
        char room = s[6];
        getline(cin, s);
        getline(cin, s);
        do {
            recursive[room].push_back(s);
            getline(cin, s);
        } while (s != "");
        getline(cin, s);
        do {
            mundane[room].push_back(s);
            if (cin.eof())
                break;
            getline(cin, s);
        } while (s != "");
        if (cin.eof())
            break;
        getline(cin, s);
    }

    auto grid = recursive['T'];
    int n = grid.size();

    // all exits are in the middle of the wall: nice input
    for (auto [_, grid] : mundane) {
        for (int i = 0; i < n; i++) {
            if (grid[i][0] == '.')
                assert(i == n / 2);
            if (grid[0][i] == '.')
                assert(i == n / 2);
            if (grid[i][n - 1] == '.')
                assert(i == n / 2);
            if (grid[n - 1][i] == '.')
                assert(i == n / 2);
        }
    }

    map<char, vector<vector<ll>>> shortest_in_room;

    // l u d r
    const int dx[] = {0, -1, 1, 0};
    const int dy[] = {-1, 0, 0, 1};
    const array<int, 2> exits[] = {
        {n / 2, 0},
        {0, n / 2},
        {n - 1, n / 2},
        {n / 2, n - 1},
    };

    for (auto [room, grid] : mundane) {
        shortest_in_room[room] = vector<vector<ll>>(4, vector<ll>(4));
        for (int exit = 0; exit < 4; exit++) {
            auto &cur = exits[exit];
            queue<array<int, 2>> q;
            q.push(cur);
            vector<vector<ll>> dist(n, vector<ll>(n, 1e18));
            dist[cur[0]][cur[1]] = 0;
            while (q.size()) {
                auto [i, j] = q.front();
                q.pop();
                for (int d = 0; d < 4; d++) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni < 0 || ni == n || nj < 0 || nj == n || grid[ni][nj] != '.' || dist[ni][nj] <= dist[i][j] + 1)
                        continue;
                    dist[ni][nj] = dist[i][j] + 1;
                    q.push({ni, nj});
                }
            }
            for (int other_exit = 0; other_exit < 4; other_exit++)
                shortest_in_room[room][exit][other_exit] = dist[exits[other_exit][0]][exits[other_exit][1]];
        }
    }

    const int LAST_LEVEL = 9;

    map<array<int, 4>, ll> mem;

    // always enter & exit from the middle (why? dunno... i read reddit megathread just for this heuristic)
    auto solve = [&](auto &&self, int room, int rec_level, int from, int to) {
        if (mem.count({room, rec_level, from, to})) {
            return mem[{room, rec_level, from, to}];
        }

        auto &cur_ans = mem[{room, rec_level, from, to}];
        cur_ans = 1e18;

        if (rec_level == LAST_LEVEL) {
            return cur_ans = shortest_in_room[room][from][to];
        }

        // shortest in recursive mode, from -> to
        auto &cur_grid = recursive[room];
        priority_queue<array<ll, 4>> q;
        vector<vector<vector<ll>>> dist(n, vector<vector<ll>>(n, vector<ll>(4, 1e18)));
        vector<vector<vector<bool>>> vis(n, vector<vector<bool>>(n, vector<bool>(4)));
        dist[exits[from][0]][exits[from][1]][from] = 0;
        q.push({0, exits[from][0], exits[from][1], from});
        while (q.size()) {
            auto [dst, i, j, cur_from] = q.top();
            q.pop();
            if (vis[i][j][cur_from])
                continue;
            vis[i][j][cur_from] = 1;
            dst = -dst;
            if (exits[to][0] == i && exits[to][1] == j) {
                cur_ans = min({cur_ans, (ll)1e18, dst + self(self, cur_grid[i][j], rec_level + 1, cur_from, to)});
            }
            for (int d = 0; d < 4; d++) {
                int ni = i + dx[d], nj = j + dy[d];
                if (ni < 0 || ni == n || nj < 0 || nj == n)
                    continue;
                ll dist_to_nxt = self(self, cur_grid[i][j], rec_level + 1, cur_from, d);
                if (dist_to_nxt >= 1e18)
                    continue;
                if (dist[ni][nj][3 - d] > dst + dist_to_nxt + 1) {
                    dist[ni][nj][3 - d] = dst + dist_to_nxt + 1;
                    q.push({-dist[ni][nj][3 - d], ni, nj, 3 - d});
                }
            }
        }

        return cur_ans;
    };

    cout << solve(solve, 'T', 0, 0, 3) << "\n";
}