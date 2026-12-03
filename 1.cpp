#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

typedef long long ll;
using namespace std;

long long solve(const vector<int>& a, bool most_common=true) {
    int n = (int)a.size();
    map<int, int> counter;
    for (int x : a) {
        counter[x] += 1;
    }
    vector<pair<int, int> > reversed;
    for (auto it : counter) {
        reversed.push_back({it.second, it.first});
    }
    sort(reversed.begin(), reversed.end());

    ll result = 1;
    int base = most_common ? (int)reversed.size() - 3 : 0;

    for (int i = base; i < base + 3; ++i) {
        result *= reversed[i].second;
    }

    return result;
}

int main() {
    vector<int> a;
    int temp;
    while (cin >> temp) {
        a.push_back(temp);
    }
    cout << "Part 1: " << solve(a) << endl;
    cout << "Part 2: " << solve(a, false) << endl;
    return 0;
}