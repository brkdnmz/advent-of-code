#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// to ignore the built-in distance function
#define distance distancee

map<string, array<int, 2>> location;
map<string, map<string, array<int, 2>>> distance;
map<string, vector<array<string, 2>>> between, endpoint;

map<string, bool> vis;

int calc_all_distances(string start, string cur, int dx, int dy) {
    if (vis[cur])
        return 0;
    vis[cur] = 1;
    bool found = !distance[start].count(cur);
    distance[start][cur] = {dx, dy};
    for (auto [nxt, dxy] : distance[cur]) {
        found |= calc_all_distances(start, nxt, dx + dxy[0], dy + dxy[1]);
    }
    return found;
}

// this one was fkin crazy

int main() {
    freopen("in.txt", "r", stdin);

    set<string> nodes;

    while (!cin.eof()) {
        string s;
        getline(cin, s);
        istringstream iss(s);
        string src;
        string foo;
        iss >> src;
        nodes.insert(src);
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
            nodes.insert(dest);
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
            nodes.insert(e1);
            nodes.insert(e2);
        }
    }

    while (1) {
        bool found = 0;
        while (1) {
            bool inner_found = 0;
            for (string node : nodes)
                vis.clear(), inner_found |= calc_all_distances(node, node, 0, 0);
            if (!inner_found)
                break;
            found = 1;
        }

        for (auto [e1, others] : endpoint) {
            for (auto [mid1, e21] : others) {
                for (auto [mid2, e22] : others) {
                    if (distance[mid1].count(mid2)) {
                        found |= !distance[e21].count(e22);
                        int dx = distance[mid1][mid2][0], dy = distance[mid1][mid2][1];
                        distance[e21][e22] = {2 * dx, 2 * dy};
                        distance[e22][e21] = {-2 * dx, -2 * dy};
                    }
                    if (distance[e21].count(e22)) {
                        found |= !distance[mid1].count(mid2);
                        int dx = distance[e21][e22][0], dy = distance[e21][e22][1];
                        distance[mid1][mid2] = {dx / 2, dy / 2};
                        distance[mid2][mid1] = {-dx / 2, -dy / 2};
                    }
                }
            }
        }
        for (auto [e1, others1] : endpoint) {
            for (auto [e2, others2] : endpoint) {
                for (auto [mid1, e12] : others1) {
                    for (auto [mid2, e22] : others2) {
                        if (distance[e1].count(e2) && distance[mid1].count(mid2) && !distance[e12].count(e22)) {
                            found = 1;
                            distance[e12][e22] = {
                                2 * distance[mid1][mid2][0] - distance[e1][e2][0],
                                2 * distance[mid1][mid2][1] - distance[e1][e2][1],
                            };
                            distance[e22][e12] = {
                                -distance[e12][e22][0],
                                -distance[e12][e22][1],
                            };
                        }
                        if (distance[e1].count(e2) && distance[e12].count(e22) && !distance[mid1].count(mid2)) {
                            found = 1;
                            distance[mid1][mid2] = {
                                (distance[e1][e2][0] + distance[e12][e22][0]) / 2,
                                (distance[e1][e2][1] + distance[e12][e22][1]) / 2,
                            };
                            distance[mid2][mid1] = {
                                -distance[mid1][mid2][0],
                                -distance[mid1][mid2][1],
                            };
                        }
                    }
                }
            }
        }
        for (auto [middle, ends] : between) {
            for (auto [e1, e2] : ends) {
                if (distance[e1].count(e2)) {
                    int dx = distance[e1][e2][0], dy = distance[e1][e2][1];
                    found |= !distance[e1].count(middle);
                    found |= !distance[e2].count(middle);
                    distance[e1][middle] = distance[middle][e2] = {dx / 2, dy / 2};
                    distance[e2][middle] = distance[middle][e1] = {-dx / 2, -dy / 2};
                }
            }
        }

        for (auto [e1, others] : endpoint) {
            for (auto [middle, e2] : others) {
                if (distance[middle].count(e2)) {
                    int dx = distance[middle][e2][0], dy = distance[middle][e2][1];
                    found |= !distance[e1].count(middle);
                    found |= !distance[e1].count(e2);
                    distance[e1][middle] = {dx, dy};
                    distance[e1][e2] = {2 * dx, 2 * dy};
                    distance[middle][e1] = {-dx, -dy};
                    distance[e2][e1] = {-2 * dx, -2 * dy};
                }
            }
        }
        while (1) {
            bool inner_found = 0;
            for (string node : nodes)
                vis.clear(), inner_found |= calc_all_distances(node, node, 0, 0);
            if (!inner_found)
                break;
            found = 1;
        }
        cout << found << endl;
        if (!found)
            break;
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

    cout << location.size() << endl;

    cout << location["X"][0] << "," << location["X"][1] << "\n";
}