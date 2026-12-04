#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool is_square(const vector<string>& a, int x1, int y1, int x2, int y2) {
    int n = (int)a.size(), m = a[0].size();
    auto good = [&](int x, int y){return x >= 0 && x < n && y >= 0 && y < m && a[x][y] == '#';};
    int dx = x2 - x1;
    int dy = y2 - y1;

    if (dx == 0 && dy == 0) {
        return false;
    }
    int x3 = x2 - dy;
    int y3 = y2 + dx;

    int x4 = x3 - dx;
    int y4 = y3 - dy;

    return good(x1, y1) && good(x2, y2) && good(x3, y3) && good(x4, y4);
}

int solve1(const vector<string>& a) {
    int n = (int)a.size(), m = a[0].size();
    int result = 0;
    for (int x1 = 0; x1 < n; ++x1) {
        for (int x2 = x1 + 1; x2 < n; ++x2) {
            for (int y = 0; y < m; ++y) {
                result += int(is_square(a, x1, y, x2, y));
            }
        }
    }

    return result;
}

int solve2(const vector<string>& a) {
    int n = (int)a.size(), m = a[0].size();
    int result = 0;
    for (int x1 = 0; x1 < n; ++x1) {
        for (int x2 = 0; x2 < n; ++x2) {
            for (int y1 = 0; y1 < m; ++y1) {
                for (int y2 = 0; y2 < m; ++y2) {
                    result += int(is_square(a, x1, y1, x2, y2));
                }
            }
        }
    }
    return result / 4;
}

int main() {
    vector<string> a;
    string temp;
    while (getline(cin, temp)) {
        a.push_back(temp);
    }

    cout << "Part 1: " << solve1(a) << endl;
    cout << "Part 2: " << solve2(a) << endl;
    return 0;
}