#include <iostream>
#include <string>
#include <vector>


using namespace std;
typedef long long ll;

string expand(const string& current, int step) {
    string result = current;
    for (int i = step - 1 + step - 1; i >= step - 1; --i) {
        result.push_back(current[i]);
    }
    return result;
}
const ll additional = 100000000000000;

char get_symbol(ll index, const string& seed) {
    ll current = (ll)seed.size();
    if (current > index) {
        return seed[(int)index];
    }
    ll step = 1;
    while (current <= index) {
        current += step;
        step++;
    }
    step--;
    ll prev = current - step;
    ll rem = index - prev;
    ll complement = step - 1 - rem;
    return get_symbol(step - 1 + complement, seed);
}

int main() {
    char buf[20];
    scanf("Seed: %s\n", buf);    
    string seed(buf);
    int start, length;
    scanf("Password start: %d\n", &start);    
    scanf("Password length: %d\n", &length);
    string current = seed;
    int step = 1;
    while (current.size() < start + length) {
        current = expand(current, step);
        step++;
    }
    cout << "Part 1: " << current.substr(start - 1, length) << endl;
    cout << "Part 2: ";
    for (ll i = additional + start - 1; i < additional + start - 1 + length; ++i) {
        cout << get_symbol(i, seed);
    }
    return 0;
}