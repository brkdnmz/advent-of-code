#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// this was a bit challenging, phew

int main() {
    freopen("in.txt", "r", stdin);
    map<int, vector<int>> g;
    while (!cin.eof()) {
        string s;
        cin >> s;
        replace(s.begin(), s.end(), '-', ' ');
        replace(s.begin(), s.end(), ',', ' ');
        istringstream iss(s);
        int u;
        iss >> u;
        while (!iss.eof()) {
            int v;
            iss >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
    }

    vector<int> corners;
    for (auto [node, neighs] : g) {
        if (neighs.size() == 2)
            corners.push_back(node);
    }

    map<int, array<int, 2>> coords;
    coords[1] = {47, 30};
    coords[2] = {29, 59};
    coords[3] = {56, 35};

    // 2026?

    map<int, map<int, int>> distances;
    for (int src : {1, 2, 3}) {
        map<int, int> dists;
        queue<int> q;
        q.push(src);
        while (q.size()) {
            int cur = q.front();
            q.pop();
            for (int nxt : g[cur]) {
                if (dists.count(nxt))
                    continue;
                dists[nxt] = dists[cur] + 1;
                q.push(nxt);
            }
        }
        distances[src] = dists;
    }
    for (int src : corners) {
        map<int, int> dists;
        queue<int> q;
        q.push(src);
        while (q.size()) {
            int cur = q.front();
            q.pop();
            for (int nxt : g[cur]) {
                if (dists.count(nxt))
                    continue;
                dists[nxt] = dists[cur] + 1;
                q.push(nxt);
            }
        }
        distances[src] = dists;
    }

    int len = min(distances[corners[0]][corners[1]], distances[corners[0]][corners[2]]);
    if (distances[corners[0]][corners[1]] > len)
        swap(corners[1], corners[2]);
    if (distances[corners[1]][corners[2]] > len)
        swap(corners[2], corners[3]);

    // go 1 to 2
    queue<int> q;
    q.push(1);
    map<int, array<int, 2>> dirs;
    dirs[1] = {0, 0};

    auto find_dir = [&](int u, int v) -> array<int, 2> {
        if (distances[corners[0]][u] < distances[corners[0]][v] && distances[corners[1]][u] < distances[corners[1]][v])
            return {-1, 0};
        if (distances[corners[1]][u] < distances[corners[1]][v] && distances[corners[2]][u] < distances[corners[2]][v])
            return {0, -1};
        if (distances[corners[2]][u] < distances[corners[2]][v] && distances[corners[3]][u] < distances[corners[3]][v])
            return {1, 0};
        if (distances[corners[3]][u] < distances[corners[3]][v] && distances[corners[0]][u] < distances[corners[0]][v])
            return {0, 1};
    };

    while (q.size()) {
        int cur = q.front();
        q.pop();
        for (int nxt : g[cur]) {
            if (dirs.count(nxt))
                continue;
            auto dir = find_dir(cur, nxt);
            dirs[nxt] = {dirs[cur][0] + dir[0], dirs[cur][1] + dir[1]};
            q.push(nxt);
        }
    }

    auto dir12 = dirs[2];
    int signs[] = {(coords[2][0] > coords[1][0]) == (dir12[0] > 0) ? 1 : -1,
                   (coords[2][1] > coords[1][1]) == (dir12[1] > 0) ? 1 : -1};

    cout << coords[1][0] + dirs[2026][0] * signs[0] << "," << coords[1][1] + dirs[2026][1] * signs[1] << "\n";
}