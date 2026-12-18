#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

typedef long long ll;
using namespace std;

int moves[4][2] = { { -1, 0 }, { 0, 1 }, { 1, 0 }, { 0, -1 } };

struct Room {
    void print_mundane() const {
        for (auto line : mundane) {
            cout << line << endl;
        }
    }
    void simplify() {
        int n = mundane.size();
        int m = mundane[0].size();
        vector<pair<int, int> > edges;
        for (int i = 0; i < n; ++i) {
            if (mundane[i][0] != '#') {
                edges.push_back({i, 0});
            }
            if (mundane[i][m - 1] != '#') {
                edges.push_back({i, m - 1});
            }
        }
        for (int j = 0; j < m; ++j) {
            if (mundane[0][j] != '#') {
                edges.push_back({0, j});
            }
            if (mundane[n - 1][j] != '#') {
                edges.push_back({n - 1, j});
            }
        }

        for (auto edge: edges) {
            queue<pair<int, int> > q;
            vector<vector<int>> vis(n, vector<int>(m, -1));
            q.push(edge);
            vis[edge.first][edge.second] = 0;
            bool dead_end = true;
            while (!q.empty()) {
                auto c = q.front();
                q.pop();
                for (int l = 0; l < 4; ++l) {
                    int tx = c.first + moves[l][0];
                    int ty = c.second + moves[l][1];
                    if (tx < 0 || tx >= n || ty < 0 || ty >= m || mundane[tx][ty] == '#') {
                        continue;
                    }
                    if (vis[tx][ty] != -1) {
                        continue;
                    }
                    vis[tx][ty] = vis[c.first][c.second] + 1;
                    q.push({tx, ty});
                    if (tx == 0 || tx == n - 1 || ty == 0 || ty == m - 1) {
                        dead_end = false;
                    }
                    
                }
            }            
            if (dead_end) {
                for (int i = 0; i < n; ++i) {
                    for (int j = 0; j < m; ++j) {
                        if (vis[i][j] != -1) {
                            mundane[i][j] = '#';
                        }
                    }
                }
            }
        }

    }
    vector<string> mundane;
    vector<string> recursive;
    char name;
};

istream& operator>>(istream& in, Room& r) {
    string temp;
    getline(in, temp);
    r.name = temp[(int)temp.size() - 3];
    getline(in, temp);
    r.recursive.clear();
    while (getline(in, temp) && temp.size()) {
        r.recursive.push_back(temp);
    }
    r.mundane.clear();
    while (getline(in, temp) && temp.size()) {
        r.mundane.push_back(temp);
    }
    getline(in, temp);
    r.simplify();
    return in;
}

struct edge {
    int from, to;
    ll distance;
};

struct Node {
    int dir;
    int x, y;
};
bool operator<(const Node& lhs, const Node& rhs) {
    if (lhs.dir != rhs.dir) {
        return lhs.dir < rhs.dir;
    }
    if (lhs.x != rhs.x) {
        return lhs.x < rhs.x;
    }
    return lhs.y < rhs.y;
}
bool operator==(const Node& lhs, const Node& rhs) {
    return lhs.dir == rhs.dir && lhs.x == rhs.x && lhs.y == rhs.y;
}

template<> struct std::hash<Node> {
    std::size_t operator()(Node const& node) const noexcept {
        return (node.x * 1000 + node.y) * 4 + node.dir;
    }
};

ostream& operator<<(ostream& out, const edge& e) {
    out << e.from << " -> " << e.to << " [" << e.distance << "]";
    return out;
}

int get_border(ll x, ll y, ll n, ll m) {
    for (int l = 0; l < 4; ++l) {
        int tx = (1 + moves[l][0]) * (n / 2);
        int ty = (1 + moves[l][1]) * (m / 2);
        if (tx == x && ty == y) {
            return l;
        }
    }
    return -1;
}
vector<edge> get_mundane_edges(const Room& r) {
    int n = r.mundane.size();
    int m = r.mundane[0].size();
    vector<int> borders;
    for (int l = 0; l < 4; ++l) {
        int tx = (1 + moves[l][0]) * (n / 2);
        int ty = (1 + moves[l][1]) * (m / 2);
        if (r.mundane[tx][ty] != '#') {
            borders.push_back(l);
        }
    }
    vector<edge> result;
    for (auto border_index : borders) {
        vector<vector<int>> vis(n, vector<int>(m, -1));
        queue<pair<int, int> > q;
        pair<int, int> border(
            (1 + moves[border_index][0]) * (n / 2), 
            (1 + moves[border_index][1]) * (m / 2)
        );
        q.push(border);
        vis[border.first][border.second] = 0;
        while (!q.empty()) {
            auto c = q.front();
            q.pop();
            for (int l = 0; l < 4; ++l) {
                int tx = c.first + moves[l][0];
                int ty = c.second + moves[l][1];
                if (tx < 0 || tx >= n || ty < 0 || ty >= m || r.mundane[tx][ty] == '#') {
                    continue;
                }
                if (vis[tx][ty] != -1) {
                    continue;
                }
                vis[tx][ty] = vis[c.first][c.second] + 1;
                q.push({tx, ty});
                int other_border_index = get_border(tx, ty, n, m);
                if (other_border_index != -1) {
                    if (border_index < other_border_index) {
                        edge e;
                        e.from = border_index;
                        e.to = other_border_index;
                        e.distance = vis[tx][ty];
                        result.push_back(e);
                    }
                }
            }
        }
    }
    return result;
}

vector<edge> get_recursive_edges(const Room& r, const vector<vector<edge>>& edges_by_name) {
    int n = r.recursive.size();
    int m = r.recursive[0].size();
    int N = n * n;
    int M = m * m;
    vector<pair<int, int>> to_check;
    for (int i = 0; i < n; ++i) {
        to_check.push_back({i, 0});
        to_check.push_back({i, m - 1});
    }
    for (int j = 0; j < m; ++j) {
        to_check.push_back({0, j});
        to_check.push_back({n - 1, j});
    }
    auto get_border_local = [&](int x, int y) {
        if (x == 0 && y == M / 2) {
            return 0;
        }
        if (x == N / 2 && y == M - 1) {
            return 1;
        }
        if (x == N - 1 && y == M / 2) {
            return 2;
        }
        if (x == N / 2 && y == 0) {
            return 3;
        }
        return -1;
    };
    set<pair<int, int>> on_border;
    for (auto tc : to_check) {
        int i = tc.first;
        int j = tc.second;
        for (auto edge : edges_by_name[r.recursive[i][j]]) {
            int tx = i * n + n / 2;
            int ty = j * m + m / 2;
            pair<ll, ll> from_edge(
                tx + moves[edge.from][0] * (n / 2),
                ty + moves[edge.from][1] * (m / 2)
            );
            pair<ll, ll> to_edge(
                tx + moves[edge.to][0] * (n / 2),
                ty + moves[edge.to][1] * (m / 2)
            );

            int border_index = get_border_local(from_edge.first, from_edge.second);
            if (border_index != -1) {
                on_border.insert(from_edge);
            }
            border_index = get_border_local(to_edge.first, to_edge.second);
            if (border_index != -1) {
                on_border.insert(to_edge);
            }
        }
    }

    auto get_position = [&](int x, int y) {
        int i = x / n;
        int j = y / m;
        for (int l = 0; l < 4; ++l) {
            int tx = i * n + n / 2 + moves[l][0] * (n / 2);
            int ty = j * m + m / 2 + moves[l][1] * (m / 2);
            if (tx == x && ty == y) {
                return Node{l, i, j};
            }
        }
        return Node{-1, -1, -1};
    };
    vector<edge> result;

    for (pair<int, int> ob : on_border) {
        unordered_map<Node, ll> dist;
        unordered_set<Node> vis;
        priority_queue<pair<ll, Node>> tc;
        tc.push({0, get_position(ob.first, ob.second)});
        while (!tc.empty()) {
            auto current = tc.top();
            tc.pop();
            Node cn = current.second;
            ll d = -current.first;
            if (vis.count(cn)) {
                continue;
            }
            vis.insert(cn);
            int candidate_border = get_border_local(cn.x * n + n / 2 + moves[cn.dir][0] * (n / 2), cn.y * m + m / 2 + moves[cn.dir][1] * (m / 2));
            if (candidate_border != -1 && candidate_border != get_border_local(ob.first, ob.second)) {
                edge e;
                e.distance = d;
                e.from = get_border_local(ob.first, ob.second);
                e.to = candidate_border;
                if (e.from < e.to) {
                    result.push_back(e);
                }
            }
            for (auto edge : edges_by_name[r.recursive[cn.x][cn.y]]) {
                if (edge.from != cn.dir && edge.to != cn.dir) {
                    continue;
                }
                int other = (edge.from == cn.dir ? edge.to : edge.from);
                int tx = cn.x * n + (n / 2) + moves[other][0] * (n / 2);
                int ty = cn.y * m + (m / 2) + moves[other][1] * (m / 2);
                auto new_pos = get_position(tx, ty);
                auto it = dist.find(new_pos);
                if (it == dist.end() || it->second > d + edge.distance) {
                    ll new_dist =  d + edge.distance;
                    dist.insert({new_pos, new_dist});
                    tc.push({-new_dist, new_pos});
                }
            }
            Node neighbor{(cn.dir + 2) % 4, cn.x + moves[cn.dir][0], cn.y + moves[cn.dir][1]};
            if (neighbor.x < 0 || neighbor.x >= n || neighbor.y < 0 || neighbor.y >= m) {
                continue;
            }
            auto nit = dist.find(neighbor);
            if (nit == dist.end() || nit->second > d + 1) {
                ll new_dist = d + 1;
                dist.insert({neighbor, new_dist});
                tc.push({-new_dist, neighbor});
            }
        }
    }

    return result;
}

int main() {
    vector<Room> rooms;
    Room temp;

    while (cin >> temp) {
        rooms.push_back(temp);
    }
    rooms.push_back(temp);
    vector<Room> room_by_name;
    room_by_name.clear();
    room_by_name.resize(128);
    for (auto room : rooms) {
        room_by_name[room.name] = room;
    }

    vector<vector<edge> > edges_by_name(128);
    for (auto room : rooms) {
        edges_by_name[room.name] = get_mundane_edges(room);
    }
    for (int i = 0; i < 9; ++i) {
        vector<vector<edge> > new_edges_by_name(128);
        for (auto room : rooms) {
            new_edges_by_name[room.name] = get_recursive_edges(room, edges_by_name);
        }
        edges_by_name = new_edges_by_name;
    }
    cout << "Part 1: ";
    for (auto edge : edges_by_name['T']) {
        cout << edge << endl;
    }
    return 0;
}