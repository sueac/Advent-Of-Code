#include <bits/stdc++.h>


using namespace std;


int mod (int a, int b) {
    return ((a % b) + b) % b;
}

string rearrange(string s) {
    unordered_map<char, int> mp;
    for (char c : s) {
        mp[c]++;
    }
    string res = "";
    for (int i = 0; i < mp['r']; i++) {
        res += 'r';
    }
    for (int i = 0; i < mp['v']; i++) {
        res += 'v';
    }
    for (int i = 0; i < mp['b']; i++) {
        res += 'b';
    }
    for (int i = 0; i < mp['g']; i++) {
        res += 'g';
    }
    for (int i = 0; i < mp['y']; i++) {
        res += 'y';
    }
    for (int i = 0; i < mp['o']; i++) {
        res += 'o';
    }
    return res;
}



int main() {

    unordered_map<char, int> mp = {
        {'r', 6},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };
    string s;
    int d = 0;
    char p = 'r';
    cin >> s;
    string new_s = rearrange(s);
    for ( char c : new_s) {
        if (p == 'r') {
            d += mp[c];
            p = c;
            std::cout << d << '\n';
        }
        else if (p == 'o') {
            d += mp[c] - 1 != 0 ?   mod(mp[c] - 1, 6) : 6;
            p = c;
            std::cout << d << '\n';
        }
        else if (p == 'y') {
            d += mp[c] - 2 != 0 ? mod(mp[c] - 2, 6) : 6;
            p = c;
            std::cout << d << '\n';
        }
        else if (p == 'g') {
            d += mp[c] - 3 != 0 ? mod(mp[c] - 3, 6) : 6;
            p = c;
            std::cout << d << '\n';
        }
        else if (p == 'b') {
            d += mp[c] - 4 != 0 ? mod(mp[c] - 4, 6) : 6;
            p = c;
            std::cout << d << '\n';
        }
        else if (p == 'v') {
            d += mp[c] - 5 != 0 ? mod(mp[c] - 5, 6) : 6;
            p = c;
            std::cout << d << '\n';
        }
    }
    std::cout << d;
    
}
