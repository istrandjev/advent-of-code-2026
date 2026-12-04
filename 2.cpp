#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

const string colors = "roygbv";
int rev_mapping[256];
int solve(const string& program) {
    int current = 0, answer = 0;
    for (char c : program) {
        int new_pos = rev_mapping[c];
        int distance = new_pos - current;
        if (distance <= 0) {
            distance += 6;
        }
        answer += distance;
        current = new_pos;
    }
    return answer;
}

bool pred(const char& lhs, const char& rhs) {
    int lhs_code = rev_mapping[lhs] ? rev_mapping[lhs] : 6;
    int rhs_code = rev_mapping[rhs] ? rev_mapping[rhs] : 6;
    return lhs_code > rhs_code;
}

int main() {
    for (int i = 0; i < 6; ++i) {
        rev_mapping[colors[i]] = i;
    }
    string program;
    cin >> program;

    cout << "Part 1: " << solve(program) << endl;
    sort(program.begin(), program.end(), pred);
    cout << "Part 2: " << solve(program) << endl;
    return 0;
}