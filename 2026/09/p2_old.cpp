#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// This is a stupid one.
// Ignore it.

int main() {
    freopen("in.txt", "r", stdin);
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

    while (1) {
        bool found = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] != '.')
                    continue;

                int can[] = {
                    j + 1 < m && i + 1 < n && (dir[grid[i][j + 1]] & DIR::left) && (dir[grid[i + 1][j]] & DIR::up),
                    j > 0 && i + 1 < n && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i + 1][j]] & DIR::up),
                    j > 0 && i > 0 && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i - 1][j]] & DIR::down),
                    j + 1 < m && i > 0 && (dir[grid[i][j + 1]] & DIR::left) && (dir[grid[i - 1][j]] & DIR::down),
                    i > 0 && i + 1 < n && (dir[grid[i - 1][j]] & DIR::down) && (dir[grid[i + 1][j]] & DIR::up),
                    j > 0 && j + 1 < m && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i][j + 1]] & DIR::left),
                };
                int must[] = {
                    j + 1 < m && i + 1 < n && (dir[grid[i][j + 1]] & DIR::left) && (dir[grid[i + 1][j]] & DIR::up) &&
                        grid[i][j + 1] != '.' && grid[i + 1][j] != '.',
                    j > 0 && i + 1 < n && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i + 1][j]] & DIR::up) &&
                        grid[i][j - 1] != '.' && grid[i + 1][j] != '.',
                    j > 0 && i > 0 && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i - 1][j]] & DIR::down) &&
                        grid[i][j - 1] != '.' && grid[i - 1][j] != '.',
                    j + 1 < m && i > 0 && (dir[grid[i][j + 1]] & DIR::left) && (dir[grid[i - 1][j]] & DIR::down) &&
                        grid[i][j + 1] != '.' && grid[i - 1][j] != '.',
                    i > 0 && i + 1 < n && (dir[grid[i - 1][j]] & DIR::down) && (dir[grid[i + 1][j]] & DIR::up) &&
                        grid[i - 1][j] != '.' && grid[i + 1][j] != '.',
                    j > 0 && j + 1 < m && (dir[grid[i][j - 1]] & DIR::right) && (dir[grid[i][j + 1]] & DIR::left) &&
                        grid[i][j - 1] != '.' && grid[i][j + 1] != '.',
                };

                if (accumulate(must, must + cands.size(), 0) == 1) {
                    found = 1;
                    for (int k = 0; k < cands.size(); k++)
                        if (must[k]) {
                            grid[i][j] = cands[k];
                        }
                } else if (accumulate(can, can + cands.size(), 0) == 1) {
                    found = 1;
                    for (int k = 0; k < cands.size(); k++)
                        if (can[k]) {
                            grid[i][j] = cands[k];
                        }
                }
            }
        }
        if (!found)
            break;
    }

    int cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cnt += grid[i][j] == '.';

    vector<vector<int>> comp(n, vector<int>(m));
    int cur_comp = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '.' || grid[i][j] == '#' || comp[i][j])
                continue;

            cur_comp++;
            queue<array<int, 2>> q;
            q.push({i, j});
            while (q.size()) {
                auto [i, j] = q.front();
                q.pop();
                if (i < 0 || i == n || j < 0 || j == m || grid[i][j] == '.' || grid[i][j] == '#' || comp[i][j])
                    continue;
                comp[i][j] = cur_comp;
                if (grid[i][j] == 'F') {
                    q.push({i + 1, j});
                    q.push({i, j + 1});
                }
                if (grid[i][j] == '-') {
                    q.push({i, j - 1});
                    q.push({i, j + 1});
                }
                if (grid[i][j] == '|') {
                    q.push({i + 1, j});
                    q.push({i - 1, j});
                }
                if (grid[i][j] == '7') {
                    q.push({i, j - 1});
                    q.push({i + 1, j});
                }
                if (grid[i][j] == 'J') {
                    q.push({i, j - 1});
                    q.push({i - 1, j});
                }
                if (grid[i][j] == 'L') {
                    q.push({i, j + 1});
                    q.push({i - 1, j});
                }
            }
        }
    }

    vector<vector<bool>> vis(n, vector<bool>(m));

    auto is_complete = [&]() {
        return !cnt;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '.') {
                    return false;
                }
            }
        }
        return true;
    };

    auto is_loop = [&](auto &&self, int i, int j, int si, int sj, char from) {
        if (i < 0 || i == n || j < 0 || j == m)
            return true; // not loop but unwanted anyway
        if (vis[i][j])
            return true;
        return false;
        if (comp[i][j] == comp[si][sj])
            return true;
        // return !(rand() % 100);
        if (from == 'u') {
            if (grid[i][j] == '|')
                return self(self, i + 1, j, si, sj, 'u');
            if (grid[i][j] == 'L')
                return self(self, i, j + 1, si, sj, 'l');
            if (grid[i][j] == 'J')
                return self(self, i, j - 1, si, sj, 'r');
        }
        if (from == 'd') {
            if (grid[i][j] == '|')
                return self(self, i - 1, j, si, sj, 'd');
            if (grid[i][j] == 'F')
                return self(self, i, j + 1, si, sj, 'l');
            if (grid[i][j] == '7')
                return self(self, i, j - 1, si, sj, 'r');
        }
        if (from == 'l') {
            if (grid[i][j] == '-')
                return self(self, i, j + 1, si, sj, 'l');
            if (grid[i][j] == '7')
                return self(self, i + 1, j, si, sj, 'u');
            if (grid[i][j] == 'J')
                return self(self, i - 1, j, si, sj, 'd');
        }
        if (from == 'r') {
            if (grid[i][j] == 'F')
                return self(self, i + 1, j, si, sj, 'u');
            if (grid[i][j] == 'L')
                return self(self, i - 1, j, si, sj, 'd');
            if (grid[i][j] == '-')
                return self(self, i, j - 1, si, sj, 'r');
        }
        return false;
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

    auto rec = [&](auto &&self, int i, int j, char from) {
        if (i < 0 || i == n || j < 0 || j == m)
            return false;
        if (grid[i][j] == '#')
            return false;
        if (vis[i][j])
            return false;

        if (from != -1)
            comp[i][j] = from == 'd'   ? comp[i + 1][j]
                         : from == 'u' ? comp[i - 1][j]
                         : from == 'l' ? comp[i][j - 1]
                                       : comp[i][j + 1];

        if (grid[i][j] == '.') {
            cnt--;
            switch (from) {
            case 'u':
                for (char c : {'|', 'L', 'J'})
                    if (can_place(i, j, c)) {
                        grid[i][j] = c;
                        if (self(self, i, j, from))
                            return true;
                    }
                cnt++;
                grid[i][j] = '.';
                return false;
            case 'd':
                for (char c : {'|', '7', 'F'})
                    if (can_place(i, j, c)) {
                        grid[i][j] = c;
                        if (self(self, i, j, from))
                            return true;
                    }
                cnt++;
                grid[i][j] = '.';
                return false;
            case 'l':
                for (char c : {'-', '7', 'J'})
                    if (can_place(i, j, c)) {
                        grid[i][j] = c;
                        if (self(self, i, j, from))
                            return true;
                    }
                cnt++;
                grid[i][j] = '.';
                return false;
            case 'r':
                for (char c : {'-', 'F', 'L'})
                    if (can_place(i, j, c)) {
                        grid[i][j] = c;
                        if (self(self, i, j, from))
                            return true;
                    }
                cnt++;
                grid[i][j] = '.';
                return false;
            default:
                break;
            }
        }

        vis[i][j] = 1;

        if (grid[i][j] == 'F') {
            bool loop = from == 'd' ? is_loop(is_loop, i, j + 1, i, j, 'l') : is_loop(is_loop, i + 1, j, i, j, 'u');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'r') {
                if (self(self, i + 1, j, 'u'))
                    return true;
            } else if (self(self, i, j + 1, 'l'))
                return true;
        }
        if (grid[i][j] == '7') {
            bool loop = from == 'd' ? is_loop(is_loop, i, j - 1, i, j, 'r') : is_loop(is_loop, i + 1, j, i, j, 'u');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'l') {
                if (self(self, i + 1, j, 'u'))
                    return true;
            } else if (self(self, i, j - 1, 'r'))
                return true;
        }
        if (grid[i][j] == 'J') {
            bool loop = from == 'u' ? is_loop(is_loop, i, j - 1, i, j, 'r') : is_loop(is_loop, i - 1, j, i, j, 'd');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'l') {
                if (self(self, i - 1, j, 'd'))
                    return true;
            } else if (self(self, i, j - 1, 'r'))
                return true;
        }
        if (grid[i][j] == 'L') {
            bool loop = from == 'u' ? is_loop(is_loop, i, j + 1, i, j, 'l') : is_loop(is_loop, i - 1, j, i, j, 'd');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'r') {
                if (self(self, i - 1, j, 'd'))
                    return true;
            } else if (self(self, i, j + 1, 'l'))
                return true;
        }
        if (grid[i][j] == '|') {
            bool loop = from == 'd' ? is_loop(is_loop, i - 1, j, i, j, 'd') : is_loop(is_loop, i + 1, j, i, j, 'u');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'd') {
                if (self(self, i - 1, j, 'd'))
                    return true;
            } else if (self(self, i + 1, j, 'u'))
                return true;
        }
        if (grid[i][j] == '-') {
            bool loop = from == 'l' ? is_loop(is_loop, i, j + 1, i, j, 'l') : is_loop(is_loop, i, j - 1, i, j, 'r');
            if (loop) {
                if (is_complete())
                    return true;
                vis[i][j] = 0;
                return false;
            }
            if (from == 'r') {
                if (self(self, i, j - 1, 'r'))
                    return true;
            } else if (self(self, i, j + 1, 'l'))
                return true;
        }

        vis[i][j] = 0;

        return false;
    };

    bool found = 0;
    for (int i = 0; i < n && !found; i++) {
        for (int j = 0; j < m && !found; j++) {
            if (grid[i][j] == '.' || grid[i][j] == '#')
                continue;
            found = 1;
            cout << rec(rec, i, j, -1) << endl;
        }
    }
    for (auto x : grid)
        cout << x << endl;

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