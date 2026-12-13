#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

// Randomized program: runs until no "Something's wrong!" in the output :D

int main() {
    freopen("in.txt", "r", stdin);
    srand(time(0));

    vector<string> grid;
    while (!cin.eof()) {
        string s;
        cin >> s;
        grid.push_back(s);
    }

    int n = grid.size(), m = grid[0].size();

    // lrud
    enum DIR { left = 8, right = 4, up = 2, down = 1 };
    map<char, int> dir;
    dir['F'] = 0b0101;
    dir['7'] = 0b1001;
    dir['J'] = 0b1010;
    dir['L'] = 0b0110;
    dir['-'] = 0b1100;
    dir['|'] = 0b0011;
    dir['.'] = 0b1111;

    vector<char> cands{'F', '7', 'J', 'L', '|', '-'};

    set<array<int, 2>> dots;

    int non_blocks = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '.')
                dots.insert({i, j});
            non_blocks += grid[i][j] != '#';
        }
    }

    auto is_loop = [&](auto &&self, int i, int j, int si, int sj, char from, int steps = 0) {
        if (grid[i][j] == '.')
            return (int)-1e9;
        if (from == -1) {
            if (grid[i][j] == '|' && (grid[i - 1][j] == '.' || grid[i + 1][j] == '.'))
                return 0;
            if (grid[i][j] == '-' && (grid[i][j - 1] == '.' || grid[i][j + 1] == '.'))
                return 0;
            if (grid[i][j] == '7' && (grid[i + 1][j] == '.' || grid[i][j - 1] == '.'))
                return 0;
            if (grid[i][j] == 'F' && (grid[i + 1][j] == '.' || grid[i][j + 1] == '.'))
                return 0;
            if (grid[i][j] == 'J' && (grid[i - 1][j] == '.' || grid[i][j - 1] == '.'))
                return 0;
            if (grid[i][j] == 'L' && (grid[i - 1][j] == '.' || grid[i][j + 1] == '.'))
                return 0;
            int loop = 0;
            if (dir[grid[i][j]] & DIR::right) {
                loop = 1 + self(self, i, j + 1, si, sj, 'l', steps + 1);
            }
            if (dir[grid[i][j]] & DIR::left) {
                loop = 1 + self(self, i, j - 1, si, sj, 'r', steps + 1);
            }
            if (dir[grid[i][j]] & DIR::up) {
                loop = 1 + self(self, i - 1, j, si, sj, 'd', steps + 1);
            }
            if (dir[grid[i][j]] & DIR::down) {
                loop = 1 + self(self, i + 1, j, si, sj, 'u', steps + 1);
            }
            return loop > 0 && loop != non_blocks ? 1 : 0;
        }
        if (i == si && j == sj) {
            return 0;
        }
        if (from == 'u') {
            if (grid[i][j] == '|')
                return 1 + self(self, i + 1, j, si, sj, 'u', steps + 1);
            if (grid[i][j] == 'L')
                return 1 + self(self, i, j + 1, si, sj, 'l', steps + 1);
            if (grid[i][j] == 'J')
                return 1 + self(self, i, j - 1, si, sj, 'r', steps + 1);
        }
        if (from == 'd') {
            if (grid[i][j] == '|')
                return 1 + self(self, i - 1, j, si, sj, 'd', steps + 1);
            if (grid[i][j] == 'F')
                return 1 + self(self, i, j + 1, si, sj, 'l', steps + 1);
            if (grid[i][j] == '7')
                return 1 + self(self, i, j - 1, si, sj, 'r', steps + 1);
        }
        if (from == 'l') {
            if (grid[i][j] == '-')
                return 1 + self(self, i, j + 1, si, sj, 'l', steps + 1);
            if (grid[i][j] == '7')
                return 1 + self(self, i + 1, j, si, sj, 'u', steps + 1);
            if (grid[i][j] == 'J')
                return 1 + self(self, i - 1, j, si, sj, 'd', steps + 1);
        }
        if (from == 'r') {
            if (grid[i][j] == 'F')
                return 1 + self(self, i + 1, j, si, sj, 'u', steps + 1);
            if (grid[i][j] == 'L')
                return 1 + self(self, i - 1, j, si, sj, 'd', steps + 1);
            if (grid[i][j] == '-')
                return 1 + self(self, i, j - 1, si, sj, 'r', steps + 1);
        }
        return 0;
    };

    auto can_place = [&](int i, int j, char c) {
        if (c == '|') {
            bool ok = i > 0 && i + 1 < n && (dir[grid[i - 1][j]] & DIR::down) && (dir[grid[i + 1][j]] & DIR::up);
            ok &= !(j && grid[i][j - 1] != '.' && (dir[grid[i][j - 1]] & DIR::right));
            ok &= !(j + 1 < m && grid[i][j + 1] != '.' && (dir[grid[i][j + 1]] & DIR::left));
            return ok;
        }
        if (c == '-') {
            bool ok = j > 0 && j + 1 < m && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i][j + 1]] & DIR::left);
            ok &= !(i && grid[i - 1][j] != '.' && (dir[grid[i - 1][j]] & DIR::down));
            ok &= !(i + 1 < n && grid[i + 1][j] != '.' && (dir[grid[i + 1][j]] & DIR::up));
            return ok;
        }
        if (c == 'F') {
            bool ok = i + 1 < n && j + 1 < m && (dir[grid[i + 1][j]] & DIR::up) && (dir[grid[i][j + 1]] & DIR::left);
            ok &= !(i && grid[i - 1][j] != '.' && (dir[grid[i - 1][j]] & DIR::down));
            ok &= !(j && grid[i][j - 1] != '.' && (dir[grid[i][j - 1]] & DIR::right));
            return ok;
        }
        if (c == '7') {
            bool ok = j > 0 && i + 1 < n && (dir[grid[i + 1][j]] & DIR::up) && (dir[grid[i][j - 1]] & DIR::right);
            ok &= !(i && grid[i - 1][j] != '.' && (dir[grid[i - 1][j]] & DIR::down));
            ok &= !(j + 1 < m && grid[i][j + 1] != '.' && (dir[grid[i][j + 1]] & DIR::left));
            return ok;
        }
        if (c == 'J') {
            bool ok = i > 0 && j > 0 && (dir[grid[i - 1][j]] & DIR::down) && (dir[grid[i][j - 1]] & DIR::right);
            ok &= !(i + 1 < n && grid[i + 1][j] != '.' && (dir[grid[i + 1][j]] & DIR::up));
            ok &= !(j + 1 < m && grid[i][j + 1] != '.' && (dir[grid[i][j + 1]] & DIR::left));
            return ok;
        }
        if (c == 'L') {
            bool ok = i > 0 && j + 1 < m && (dir[grid[i - 1][j]] & DIR::down) && (dir[grid[i][j + 1]] & DIR::left);
            ok &= !(i + 1 < n && grid[i + 1][j] != '.' && (dir[grid[i + 1][j]] & DIR::up));
            ok &= !(j && grid[i][j - 1] != '.' && (dir[grid[i][j - 1]] & DIR::right));
            return ok;
        }

        return false; // unreachable
    };

    auto deduce = [&]() {
        set<array<int, 2>> inserted;

        while (1) {
            bool found = 0;
            for (auto [i, j] : dots) {
                if (grid[i][j] != '.')
                    continue;
                int cnt = 0;
                for (char c : {'|', '-', 'F', '7', 'L', 'J'}) {
                    cnt += can_place(i, j, c);
                }

                if (cnt == 1) {
                    found = 1;
                    for (char c : {'|', '-', 'F', '7', 'L', 'J'}) {
                        if (can_place(i, j, c)) {
                            grid[i][j] = c;
                            inserted.insert({i, j});
                        }
                    }
                }
            }
            if (!found)
                break;
        }

        return inserted;
    };

    for (auto [i, j] : deduce())
        dots.erase({i, j});

    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    auto rec = [&](auto &&self, vector<array<int, 2>> &group, int idx) {
        if (idx == group.size())
            return true;
        auto &[i, j] = group[idx];
        assert(grid[i][j] == '.');
        char a[] = {'|', '-', 'F', '7', 'L', 'J'};
        random_shuffle(a, a + 6); // this is the random part
        for (char c : a) {
            if (!can_place(i, j, c))
                continue;
            grid[i][j] = c;
            if (is_loop(is_loop, i, j, i, j, -1)) {
                continue;
            }
            bool ok = self(self, group, idx + 1);
            if (ok)
                return true;
        }
        grid[i][j] = '.';
        return false;
    };

    vector<vector<bool>> vis(n, vector<bool>(m));
    vector<vector<array<int, 2>>> groups;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (vis[i][j] || grid[i][j] != '.')
                continue;
            vector<array<int, 2>> group;
            queue<array<int, 2>> q;
            q.push({i, j});
            vis[i][j] = 1;
            while (q.size()) {
                auto [i, j] = q.front();
                q.pop();
                group.push_back({i, j});
                for (int d = 0; d < 4; d++) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni < 0 || ni == n || nj < 0 || nj == m || grid[ni][nj] != '.' || vis[ni][nj])
                        continue;
                    vis[ni][nj] = 1;
                    q.push({ni, nj});
                }
            }
            groups.push_back(group);
        }
    }

    auto original_grid = grid;
    while (1) {
        bool ok = 1;
        for (auto group : groups) {
            ok &= rec(rec, group, 0);
            if (!ok) {
                cout << "Something's wrong!" << endl;
                break;
            }
        }
        if (ok)
            break;
        grid = original_grid;
    }

    map<char, int> base_cost;
    base_cost['|'] = 2;
    base_cost['-'] = 3;
    base_cost['F'] = 5;
    base_cost['7'] = 7;
    base_cost['L'] = 11;
    base_cost['J'] = 13;

    auto get_cost = [&](int i, int j) { return base_cost[grid[i][j]] * (i + 1000 * j + 1); };

    ll cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cost += get_cost(i, j);

    cout << cost << "\n";
}