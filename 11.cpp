#include <iostream>
#include <regex>
#include <string>
#include <vector>

typedef long long ll;
using namespace std;

struct instruction {
    instruction(const string& s) {
        regex pattern("acc = (-?[0-9]+|acc) ([+-]) (-?[0-9]+|acc)( if acc ([><]) (-?[0-9]+))?");
        std::smatch matches;
        if(regex_search(s, matches, pattern)) {
            if (matches[4].str().size()) {
                has_limit = true;
                limit = atoll(matches[6].str().c_str());
                greater = (matches[5].str() == ">");
            } else {
                has_limit = false;
                limit = 0;
            }
            
            if (matches[1] != "acc") {
                offset = atoll(matches[1].str().c_str());
            } else if (matches[3] != "acc") {
                offset = atoll(matches[3].str().c_str());
            }
            if (matches[2] == '-') {
                multiple = -1;
            } else {
                multiple = 1;
            }
        }
    }
    bool should_run(const ll& acc) const {
        if (!has_limit) {
            return true;
        }
        if (greater) {
            return acc > limit;
        } else {
            return acc < limit;
        }
    }
    ll get_acc(const ll& acc) const {
        if (!should_run(acc)) {
            return acc;
        }
        return acc * multiple + offset;
    }
    ll reverse(const ll& value) const {
        return (value - offset) / multiple;
    }

    pair<ll, ll> get_prev_interval(const ll& from, const ll& to) const {
        ll minv = reverse(from);
        ll maxv = reverse(to);
        return {min(minv, maxv), max(minv, maxv)};
    }
    
    vector<pair<ll, ll>> reverse_interval(const pair<ll, ll>& interval) const {
        if (!has_limit) {
            return vector<pair<ll, ll>>(1, get_prev_interval(interval.first, interval.second));
        }
        
        if (greater) {
            vector<pair<ll, ll>> result;
            ll pivot = get_acc(limit + 1);
            ll prev_pivot = get_acc(limit + 2);
            if (prev_pivot > pivot) {
                if (pivot <= interval.second) {
                    result.push_back(get_prev_interval(max(pivot, interval.first), interval.second));
                }
            } else {
                if (pivot >= interval.first) {
                    result.push_back(get_prev_interval(interval.first, min(pivot, interval.second)));
                }
            }
            if (limit >= interval.first) {
                result.push_back({interval.first, min(limit, interval.second)});
            }
            return result;
        } else {
            vector<pair<ll, ll>> result;
            ll pivot = get_acc(limit - 1);
            ll prev_pivot = get_acc(limit - 2);
            if (prev_pivot < pivot) {
                if (interval.first <= pivot) {
                    result.push_back(get_prev_interval(interval.first, min(pivot, interval.second)));
                }
            } else {
                if (interval.second >= pivot) {
                    result.push_back(get_prev_interval(max(pivot, interval.first), interval.second));
                }
            }

            if (limit <= interval.second) {
                result.push_back({max(limit, interval.first), interval.second});
            }
            return result;
        }
    }
    ll multiple;
    ll limit;
    bool greater, has_limit;
    ll offset;
};

ll solve1(const vector<instruction>& instructions, ll start) {
    ll value = start;
    for (int i = 0; i < (int)instructions.size(); ++i) {
        value = instructions[i].get_acc(value);
    }
    return value;
}

vector<pair<ll, ll>> get_intervals(const vector<instruction>& instructions, int index, const vector<pair<ll, ll>>& intervals) {
    if (index < 0) {
        return intervals;
    }
    vector<pair<ll, ll> > intermediate;
    for (auto interval: intervals) {
        auto prev_intervals = instructions[index].reverse_interval(interval);
        for (auto prev_interval: prev_intervals) {
            intermediate.push_back(prev_interval);
        }
    }
    sort(intermediate.begin(), intermediate.end());
    vector<pair<ll, ll>> result;
    for (int i = 0; i < (int)intermediate.size(); ++i) {
        if (i == 0) {
            result.push_back(intermediate[i]);
            continue;
        }
        if (intermediate[i].first <= result.back().second + 1) {
            pair<ll, ll> combined(min(result.back().first, intermediate[i].first), max(intermediate[i].second, result.back().second));
            result.pop_back();
            result.push_back(combined);
        } else {
            result.push_back(intermediate[i]);
        }
    }
    result = get_intervals(instructions, index - 1, result);
    return result;
}

ll solve2(const vector<instruction>& instructions) {
    pair<ll, ll> current(2026, 2026);

    vector<pair<ll, ll>> result = get_intervals(instructions, (int)instructions.size() - 1, vector<pair<ll, ll>>(1, current));
    ll answer = 0;
    for (auto interval: result) {
        answer += interval.second - interval.first + 1;
    }
    return answer;
}

int main() {
    string temp;
    vector<instruction> instructions;
    while (getline(cin, temp)) {
        instructions.emplace_back(temp);
    }
    cout << "Part 1: " << solve1(instructions, 2026) << endl;
    cout << "Part 2: " << solve2(instructions) << endl;


    return 0;
}
