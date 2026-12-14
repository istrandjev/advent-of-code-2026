#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
typedef long long ll;


const char* symbols = "|-F7JL";

unordered_map<char, vector<pair<int, int>>> moves;

bool can_be(const vector<string>&a, int i, int j, const char& c) {
    int n = (int)a.size();
    int m = (int)a[0].size();

    for (auto move: moves[c]) {
        int tx = i + move.first;
        int ty = j + move.second;
        if (tx < 0 || tx >= n || ty < 0 || ty >= m || a[tx][ty] == '#') {
            return false;
        }

        if (a[tx][ty] == '.') {
            continue;
        }
        bool compatible = false;
        for (auto other_move : moves[a[tx][ty]]) {
            int ttx = tx + other_move.first;
            int tty = ty + other_move.second;
            if (ttx == i && tty == j) {
                compatible = true;
                break;
            }
        }
        if (!compatible) {
            return false;
        }
    }
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (abs(dx) + abs(dy) != 1) {
                continue;
            }
            int tx = i + dx;
            int ty = j + dy;
            if (tx < 0 || tx >= n || ty < 0 || ty >= m || a[tx][ty] == '#') {
                continue;
            }

            for (auto move: moves[a[tx][ty]]) {
                int ttx = tx + move.first;
                int tty = ty + move.second;
                if (ttx == i && tty == j) {
                    bool compatible = false;
                    for (auto other_move : moves[c]) {
                        if (i + other_move.first == tx && j + other_move.second == ty) {
                            compatible = true;
                            break;
                        }
                    }
                    if (!compatible) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
void deduce_all(vector<string>& a) {
    int n = (int)a.size();
    int m = (int)a[0].size();

    bool found = true;
    while (found) {
        found = false;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (a[i][j] != '.') {
                    continue;
                }
                vector<char> possible;
                for (int l = 0; l < 6; ++l) {
                    if (can_be(a, i, j, symbols[l])) {
                        possible.push_back(symbols[l]);
                    }
                }
                if (possible.size() == 1) {
                    a[i][j] = possible.back();
                    found = true;
                }
            }
        }
    }
}
bool has_partial_cycle(const vector<string>& a) {
    int n = (int)a.size();
    int m = (int)a[0].size();
    
    int target = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            target += a[i][j] != '#';
        }
    }
    vector<vector<int> > vis(n, vector<int>(m, -1));
    vector<vector<int> > dist(n, vector<int>(m, -1));
    int group = 0;
    int total = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (vis[i][j] != -1) {
                continue;
            }
            if (a[i][j] == '#' || a[i][j] == '.') {
                continue;
            }
            queue<pair<int, int>> q;
            
            q.push({i, j});
            vis[i][j] = group;
            total++;
            dist[i][j] = 0;
            while (!q.empty()) {
                auto c = q.front();
                int x = c.first, y = c.second;
                q.pop();
                for (auto move: moves[a[x][y]]) {
                    int tx = x + move.first;
                    int ty = y + move.second;
                    if (tx < 0 || tx >= n || ty < 0 || ty >= m) {
                        continue;
                    }
                    if (vis[tx][ty] == -1) {
                        vis[tx][ty] = group;
                        total++;
                        dist[tx][ty] = dist[x][y] + 1;
                        q.push({tx, ty});
                        continue;
                    }
                    if (vis[tx][ty] == group && dist[tx][ty] != dist[x][y] - 1 && target != total) {
                        return true;
                    }
                }
            }
            group++;
        }
    }
    return false;
}
ll get_tile_time(const char& c) {
    switch (c)
    {
    case '|': return 2;
    case '-': return 3;
    case 'F': return 5;
    case '7': return 7;
    case 'L': return 11;
    case 'J': return 13;
    default:
        throw "Unsupported tile value";
    }
}

ll hash_board(const vector<string>& a) {
    int n = (int)a.size();
    int m = (int)a[0].size();
    ll result = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == '#' || a[i][j] == '.') {
                continue;
            }
            result += get_tile_time(a[i][j]) * ((ll)i + (ll)j * 1000LL + 1);
        }
    }
    return result;
}
void populate_moves() {
    moves['|'] = {{-1, 0}, {1, 0}};
    moves['-'] = {{0, -1}, {0, 1}};
    moves['F'] = {{0, 1}, {1, 0}};
    moves['7'] = {{0, -1}, {1, 0}};
    moves['L'] = {{0, 1}, {-1, 0}};
    moves['J'] = {{0, -1}, {-1, 0}};
}

vector<string> solve2(const vector<string>& a) {
    vector<string> current = a;
    
    int n = (int)a.size();
    int m = (int)a[0].size();

    while (true) {
        bool has_missing = false;
        for (int i = 0 ;i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (current[i][j] == '.') {
                    has_missing = true;
                }
            }
        }
        if (!has_missing) {
            break;
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (current[i][j] == '.') {
                    vector<char> possible;
                    for (int l = 0; l < 6; ++l) {
                        if (can_be(current, i, j, symbols[l])) {
                            vector<string> temp = current;
                            temp[i][j] = symbols[l];
                            deduce_all(temp);
                            if (!has_partial_cycle(temp)) {
                                possible.push_back(symbols[l]);
                            }
                        }
                    }
                    if (possible.size() == 1) {
                        vector<string> temp = current;
                        temp[i][j] = possible.back();
                        deduce_all(temp);
                        current = temp;
                    } 
                }
            }
        }
    }
    return current;
}
int main() {
    vector<string> a;
    string temp;
    populate_moves();
    while (getline(cin, temp)) {
        a.push_back(temp);
    }
    deduce_all(a);
    cout << "Part 1: " << hash_board(a) << endl;
    auto solution2 = solve2(a);
    cout << "Part 2: " << hash_board(solution2) << endl;
    return 0;
}