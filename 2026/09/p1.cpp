#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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
                            cost += get_cost(i, j);
                        }
                } else if (accumulate(can, can + cands.size(), 0) == 1) {
                    found = 1;
                    for (int k = 0; k < cands.size(); k++)
                        if (can[k]) {
                            grid[i][j] = cands[k];
                            cost += get_cost(i, j);
                        }
                }
            }
        }
        if (!found)
            break;
    }

    // for (auto x : grid) {
    //     cout << x << "\n";
    // }

    cout << cost << "\n";
}