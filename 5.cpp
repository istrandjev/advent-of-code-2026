#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

typedef long long ll;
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

struct Operation {
    virtual ll apply(ll current) = 0;
};

struct Multiply : public Operation {
    Multiply(ll _value) : value(_value){}
    ll apply(ll current) {
        return current * value;
    }

    ll value;
};

struct Divide : public Operation {
    Divide(ll _value) : value(_value){}
    ll apply(ll current) {
        return current / value;
    }
    ll value;
};
struct Replace : public Operation {
    Replace(int _x, int _y) : x(_x), y(_y){}
    ll apply(ll current) {
        if (current == 0) {
            return x == 0 ? y : 0;
        }
        vector<int> digits;
        while (current) {
            if (current % 10 == x) {
                digits.push_back(y);
            } else {
                digits.push_back(current % 10);
            }
            current /= 10;
        }
        reverse(digits.begin(), digits.end());
        ll value = 0;
        for (int digit : digits) {
            value = value * 10 + digit;
        }
        return value;
    }
    int x, y;
};
struct Append : public Operation {
    Append(int _x) : x(_x) {}
    ll apply(ll current) {
        if (current == 0) {
            return x;
        } 
        return current * 10LL + x;
    }
    int x;
};

struct Backspace : public Operation {
    ll apply(ll current) {
        return current / 10;
    }
};

struct Oct : public Operation {
    ll apply(ll current) {
        vector<int> oct_digits;
        while (current) {
            oct_digits.push_back(current % 8);
            current /= 8;
        }
        reverse(oct_digits.begin(), oct_digits.end());
        ll value = 0;
        for (int oct_digit : oct_digits) {
            value = value * 10 + oct_digit;
        }
        return value;
    }
};
vector<Operation*> commands;
Operation* parse_command(const string& command) {
    string temp = command.substr(1, (int)command.size() - 2);
    if (temp == "bksp") {
        return new Backspace();
    }
    if (temp == "oct") {
        return new Oct();
    }
    if (temp[0] == '/') {
        return new Divide(atoi(temp.substr(1).c_str()));
    }
    if (temp[0] == '*') {
        return new Multiply(atoi(temp.substr(1).c_str()));
    }
    size_t position = temp.find("->");
    if (position == string::npos) {
        return new Append(atoi(temp.c_str()));
    } else {
        return new Replace(atoi(temp.substr(0, position).c_str()), atoi(temp.substr(position + 2).c_str()));
    }
}

int solve(int limit) {
    unordered_map<ll, int> vis;
    vis[0] = 0;
    queue<ll> q;
    q.push(0);
    
    while (!q.empty()) {
        ll c = q.front();
        q.pop();
        int distance = vis.find(c)->second;
        for (auto command : commands) {
            ll temp = command->apply(c);
            if (temp >= 10000) {
                continue;
            }
            auto it = vis.find(temp);
            if (it == vis.end() && distance < limit) {
                q.push(temp);
                vis.insert({temp, distance + 1});
            }
        }
    }
    ll res = 0;
    for (auto it : vis) {
        res += it.first;
    }
    return res;
}
int main() {
    string temp;
    getline(cin, temp);
    auto command_strings = split(temp);
    for (string command : command_strings) {
        commands.push_back(parse_command(command));
    }
    cout << "Part 1: " << solve(3) << endl;
    cout << "Part 2: " << solve(10000) << endl;
    return 0;
}