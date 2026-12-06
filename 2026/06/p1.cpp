#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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

    vector<map<int, int>> distances;
    for (auto [src, neighs] : g) {
        if (neighs.size() != 2)
            continue;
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
        distances.push_back(dists);
    }

    for (auto [node, _] : g) {
        bool mid = 1;
        for (auto dists : distances)
            mid &= dists[node] == distances[0][node];
        if (mid) {
            cout << node << "\n";
            return 0;
        }
    }
}