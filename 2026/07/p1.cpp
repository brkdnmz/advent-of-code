#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    freopen("in.txt", "r", stdin);

    map<string, array<int, 2>> location;
    map<string, map<string, array<int, 2>>> distance;
    map<string, vector<array<string, 2>>> between, endpoint;

    while (!cin.eof()) {
        string s;
        getline(cin, s);
        istringstream iss(s);
        string src;
        string foo;
        iss >> src;
        if (s.find("at") != string::npos) {
            string foo;
            iss >> foo;
            iss >> foo;
            string coords;
            iss >> coords;
            int comma = coords.find(",");
            int x = stoi(coords.substr(0, comma));
            int y = stoi(coords.substr(comma + 1));
            location[src] = {x, y};
        } else if (s.find("from") != string::npos) {
            iss >> foo;
            string dist;
            iss >> dist;
            int comma = dist.find(",");
            int dx = stoi(dist.substr(0, comma));
            int dy = stoi(dist.substr(comma + 1));
            iss >> foo;
            string dest;
            iss >> dest;
            distance[src][dest] = {-dx, -dy};
            distance[dest][src] = {dx, dy};
        } else { // between
            iss >> foo;
            iss >> foo;
            string e1;
            iss >> e1;
            iss >> foo;
            string e2;
            iss >> e2;
            between[src].push_back({e1, e2});
            endpoint[e1].push_back({src, e2});
            endpoint[e2].push_back({src, e1});
        }
    }

    queue<string> q;
    map<string, bool> vis;
    for (auto [src, loc] : location) {
        q.push(src);
        vis[src] = 1;
    }

    while (q.size()) {
        string cur = q.front();
        q.pop();
        for (auto [nxt, dist] : distance[cur]) {
            if (vis[nxt])
                continue;
            vis[nxt] = 1;
            location[nxt] = {location[cur][0] + dist[0], location[cur][1] + dist[1]};
            q.push(nxt);
        }

        for (auto [e1, e2] : between[cur]) {
            if (vis[e1] && !vis[e2]) {
                vis[e2] = 1;
                location[e2] = {
                    2 * location[cur][0] - location[e1][0],
                    2 * location[cur][1] - location[e1][1],
                };
                q.push(e2);
            }
            if (!vis[e1] && vis[e2]) {
                vis[e1] = 1;
                location[e1] = {
                    2 * location[cur][0] - location[e2][0],
                    2 * location[cur][1] - location[e2][1],
                };
                q.push(e1);
            }
        }
        for (auto [in_between, e2] : endpoint[cur]) {
            if (vis[in_between] && !vis[e2]) {
                vis[e2] = 1;
                location[e2] = {
                    2 * location[in_between][0] - location[cur][0],
                    2 * location[in_between][1] - location[cur][1],
                };
                q.push(e2);
            }
            if (!vis[in_between] && vis[e2]) {
                vis[in_between] = 1;
                location[in_between] = {
                    (location[cur][0] + location[e2][0]) / 2,
                    (location[cur][1] + location[e2][1]) / 2,
                };
                q.push(in_between);
            }
        }
    }

    cout << location["SHOVEL"][0] << "," << location["SHOVEL"][1] << "\n";
}