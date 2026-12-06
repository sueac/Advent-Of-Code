#include <bits/stdc++.h>

using namespace std;

int main() {
    int t = 0;
    ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Could not open the file!\n";
        return 1;
    }
    std::string s(
        (std::istream_iterator<char>(file)),
        std::istream_iterator<char>()
    );

    for (int p = 1; p <= s.length(); p++) {
        bool pass = true;
        vector<char> seen(p, '?');
        for (int i = 0; i < s.length(); i++) {
            if (s[i] !='?' && seen[i%p] == '?') {
                seen[i%p] = s[i];
            } else if (seen[i%p] != '?' && s[i] != '?' && s[i] != seen[i%p]) {
                pass = false;
                break;
            }
        }
        if (pass) {
            t+=p;
            break;
        }
    }
    cout << t;
}



