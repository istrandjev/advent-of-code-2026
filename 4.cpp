#include <iostream>
#include <string>

using namespace std;

bool is_consistent(const string& s, int len) {
    for (int i = 0; i < len; ++i) {
        char so_far = '?';
        for (int j = i; j < (int)s.size(); j += len) {
            if (so_far != '?' && s[j] != '?' && s[j] != so_far) {
                return false;
            }
            if (s[j] != '?') {
                so_far = s[j];
            }
        }
    }
    return true;
}

int get_shortest(const string& s) {
    for (int len = 1; len < (int)s.size(); ++len) {
        if (is_consistent(s, len)) {
            return len;
        }
    }
    return (int)s.size();
}

int main() {
    string temp;
    int res1 = 0;
    string combined;
    while (getline(cin, temp)) {
        combined += temp;
        res1 += get_shortest(temp);
    }
    cout << "Part 1: " << res1 << endl;
    cout << "Part 2: " << get_shortest(combined) << endl;
    return 0;
}