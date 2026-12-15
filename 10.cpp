#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

using namespace std;
typedef long long ll;
int moves[4][2] = { { -1, 0 }, { 0, 1 }, { 1, 0 }, { 0, -1 } };

int solve1(const vector<string>& a) {
    int n = (int)a.size();
    int m = (int)a[0].size();
    vector<pair<int, int> > robots, shelters;
    for (int i = 0 ; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == '@') {
                robots.push_back({i, j});
            } else if (a[i][j] == 'S') {
                shelters.push_back({i, j});
            }
        }
    }
    vector<vector<vector<int>>> vis(robots.size());
    for (int ri = 0; ri < (int)robots.size(); ++ri) {
        vis[ri].clear();
        vis[ri].resize(n, vector<int>(m, -1));
        queue<pair<int, int>> q;
        q.push({robots[ri].first, robots[ri].second});
        vis[ri][robots[ri].first][robots[ri].second] = 0;
        while (!q.empty()) {
            auto c = q.front();
            q.pop();
            for (int l = 0; l < 4; ++l) {
                int tx = c.first + moves[l][0];
                int ty = c.second + moves[l][1];
                if (tx < 0 || tx >= n || ty < 0 || ty >= m || a[tx][ty] == '#') {
                    continue;
                }
                if (vis[ri][tx][ty] != -1) {
                    continue;
                }
                vis[ri][tx][ty] = vis[ri][c.first][c.second] + 1;
                q.push({tx, ty});
            }
        }
    }
    vector<int> matching(shelters.size());
    for (int i = 0; i < (int)shelters.size(); ++i) {
        matching[i] = i;
    }
    int best = 1000000000;
    do {
        int current = 0;
        bool possible = true;
        for (int ri = 0; ri < (int)robots.size(); ++ri) {
            const pair<int, int> shelter = shelters[matching[ri]];
            if (vis[ri][shelter.first][shelter.second] == -1) {
                possible = false;
                break;
            }
            current += vis[ri][shelter.first][shelter.second];
        }
        if (possible) {
            best = min(best, current);
        }
    } while(next_permutation(matching.begin(), matching.end()));
    return best;
}

int solve2(const vector<string>& a) {
    int n = (int)a.size();
    int m = (int)a[0].size();
    vector<pair<int, int> > robots, shelters;
    for (int i = 0 ; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == '@') {
                robots.push_back({i, j});
            } else if (a[i][j] == 'S') {
                shelters.push_back({i, j});
            }
        }
    }
    int max_robots = 9;
    map<vector<pair<int, int>>, int> vis;
    vector<pair<int, int>> current;
    for (auto r : robots) {
        current.push_back(r);
        if (current.size() == max_robots) { 
            break;
        }
    }
    sort(current.begin(), current.end());
    queue<vector<pair<int, int>>> q;
    q.push(current);
    while (!q.empty()) {
        vector<pair<int, int>> c = q.front();
        q.pop();
        for (int l = 0; l < 4; ++l) {
            vector<pair<int, int>> temp = c;
            for (int i = 0; i < (int)temp.size(); ++i) {
                int tx = temp[i].first + moves[l][0];
                int ty = temp[i].second + moves[l][1];
                if (tx < 0 || tx >= n) {
                    tx = temp[i].first;
                }
                if (ty < 0 || ty >= m) {
                    ty = temp[i].second;
                }
                if (a[tx][ty] == '#') {
                    tx = temp[i].first;
                    ty = temp[i].second;
                }
                temp[i].first = tx;
                temp[i].second = ty;
            }
            sort(temp.begin(), temp.end());
            if (vis.count(temp)) {
                continue;
            }
            int covered = 0;
            for (auto t : temp) {
                if (a[t.first][t.second] == 'S') {
                    covered++;
                }
            }
            if (covered == shelters.size() || covered == max_robots) {
                return vis[c] + 1;
            }
            vis[temp] = vis[c] + 1;
            q.push(temp);
        }
    }
    return -1;
}
int main() {
    string temp;
    vector<vector<string>> levels;
    vector<string> current;
    while (getline(cin, temp)) {
        if (temp.size() == 0) {
            levels.push_back(current);
            current.clear();
        } else {
            current.push_back(temp);
        }
    }
    levels.push_back(current);
    ll res1 = 1;
    for (int i = 0; i < (int)levels.size(); ++i) {
        res1 *= solve1(levels[i]);
    }
    cout << "Part 1: " << res1 << endl;
    ll res2 = 1;
    for (int i = 0; i < (int)levels.size(); ++i) {
        ll temp = solve2(levels[i]) - 1;
        cout << "Solved " << i << " " << temp << endl;
        res2 *= temp;
    }
    cout << "Part 2: " << res2 << endl;
    return 0;
}