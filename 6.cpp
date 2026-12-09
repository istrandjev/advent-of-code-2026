#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

vector<string> split(const string& s, char delim=' ') {
    vector<string> res;
    string cur;
    for (auto c : s) {
        if (c == delim) {
            res.push_back(cur);
            cur = "";
        } else {
            cur.push_back(c);
        }
    }
    if (s.back() != delim) {
        res.push_back(cur);
    }
    return res;
}

unordered_map<int, int> mapping;
vector<int> node_numbers;

int get_node(int number) {
    auto it = mapping.find(number);
    if (it != mapping.end()) {
        return it->second;
    }
    mapping.insert({number, (int)node_numbers.size()});
    node_numbers.push_back(number);
    return (int)node_numbers.size() - 1;
}
vector<vector<int>> parse_graph() {
    string temp;
    vector<pair<int, int>> edges;
    while (getline(cin, temp)) {
        auto parts = split(temp, '-');
        int parent = get_node(atoi(parts[0].c_str()));
        auto kids = split(parts[1], ',');
        for (auto kid: kids) {
            int kid_code = get_node(atoi(kid.c_str()));
            edges.push_back({parent, kid_code});
        }
    }
    vector<vector<int>> ne(node_numbers.size());
    for (auto edge: edges) {
        ne[edge.first].push_back(edge.second);
        ne[edge.second].push_back(edge.first);
    }
    return ne;
}

int solve1(const vector<vector<int>>& ne) {
    int n = ne.size();
    queue<int> q;
    vector<int> dist(n, -1);
    for (int i = 0; i < n; ++i) {
        if (ne[i].size() == 2) {
            q.push(i);
            dist[i] = 0;
        }
    }
    int last_node;
    while (!q.empty()) {
        int c = q.front();
        q.pop();
        for (int next : ne[c]) {
            if (dist[next] != -1) {
                continue;
            }
            dist[next] = dist[c] + 1;
            last_node = next;
            q.push(next);
        }
    }
    return node_numbers[last_node];
}

int get_distance(int node1, int node2, const vector<vector<int>>& ne) {
    int from = get_node(node1);
    int to = get_node(node2);
    queue<int> q;
    q.push(from);
    vector<int> dist(node_numbers.size(), -1);
    dist[from] = 0;
    while(!q.empty()) {
        int c = q.front();
        q.pop();
        for (int next : ne[c]) {
            if (dist[next] != -1) {
                continue;
            }
            dist[next] = dist[c] + 1;
            if (next == to) {
                break;
            }
            q.push(next);
        }
    }
    return dist[to];
}

pair<int, int> determine_unique(const vector<vector<int>>& ne, vector<pair<int, int>> coords, int vertex) {
    vector<int> distances;
    for (int i = 1; i <= (int)coords.size(); ++i) {
        distances.push_back(get_distance(i, vertex, ne));
    }
    vector<pair<int, int>> possibilities;
    for (int x = -100; x < 100; ++x) {
        for (int y = -100; y < 100; ++y) {
            bool good = true;
            for (int i = 0; i < (int)coords.size(); ++i) {
                int dist = abs(coords[i].first - x) + abs(coords[i].second - y);
                if (dist !=  distances[i]) {
                    good = false;
                    break;
                }
            }
            if (good) {
                possibilities.push_back({x, y});
            }
        }
    }
    if (possibilities.size() == 1) {
        return possibilities.back();
    }
    return {-1, -1};
}

pair<int, int> solve2(const vector<vector<int>>& ne) {
    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.
    vector<pair<int, int>> coords = {
        {47, 30},
        {29, 59},     
        {56, 35},
    };

    for (int i = 4;;++i) {
        pair<int, int> next = determine_unique(ne, coords, i);
        if (next.first == -1) {
            break;
        } else {
            coords.push_back(next);
        }
    }

    pair<int, int> answer = determine_unique(ne, coords, 2026);
    return answer;
}

int main() {
    vector<vector<int>> ne = parse_graph();
    cout << "Part 1: " << solve1(ne) << endl;

    auto res2 = solve2(ne);
    cout << "Part 2: " << res2.first << "," << res2.second << endl;
    return 0;
}