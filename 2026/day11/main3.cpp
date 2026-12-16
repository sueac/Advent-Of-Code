#include <bits/stdc++.h>

using namespace std;
using ll = long long;

struct Piece {
    ll a, b, m;   // every value in [a, b] is held by m inputs
};

int main() {
    const ll B = 1000000000000000000LL;   // 10^13: start with every input in [-B, B]
    const ll TARGET = 2026;

    // read and tokenize every instruction once
    vector<vector<string>> cmds;
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        vector<string> words;
        string w;
        while (iss >> w) words.push_back(w);
        if (!words.empty()) cmds.push_back(words);   // skip blank lines
    }

    vector<Piece> pieces = {{-B, B, 1}};

    for (const auto& s : cmds) {
        // "acc = acc + X [if acc < Y]"  or  "acc = X - acc [if acc > Y]"
        bool isPlus = (s[3] == "+");
        ll X = isPlus ? stoll(s[4]) : stoll(s[2]);
        bool hasCond = s.size() > 5;
        char cmp = hasCond ? s[7][0] : ' ';
        ll Y = hasCond ? stoll(s[8]) : 0;

        vector<Piece> moved;

        for (const Piece& p : pieces) {
            // 1. split into the part that runs and the part that stays
            ll runLo, runHi, stayLo, stayHi;
            if (!hasCond) {
                runLo = p.a; runHi = p.b;
                stayLo = 1;  stayHi = 0;           // empty
            } else if (cmp == '<') {
                runLo = p.a;              runHi = min(p.b, Y - 1);
                stayLo = max(p.a, Y);     stayHi = p.b;
            } else {  // '>'
                runLo = max(p.a, Y + 1);  runHi = p.b;
                stayLo = p.a;             stayHi = min(p.b, Y);
            }

            // 2. transform the part that runs
            if (runLo <= runHi) {
                if (isPlus) moved.push_back({runLo + X, runHi + X, p.m});
                else        moved.push_back({X - runHi, X - runLo, p.m});
            }

            // 3. the part that stays keeps its values
            if (stayLo <= stayHi) {
                moved.push_back({stayLo, stayHi, p.m});
            }
        }

        // 4. merge overlaps with a difference map
        map<ll, ll> diff;
        for (const Piece& p : moved) {
            diff[p.a] += p.m;
            diff[p.b + 1] -= p.m;
        }

        pieces.clear();
        ll running = 0;
        for (auto it = diff.begin(); it != diff.end(); ++it) {
            running += it->second;
            auto nxt = next(it);
            if (nxt == diff.end()) break;
            if (running != 0) pieces.push_back({it->first, nxt->first - 1, running});
        }

        cerr << pieces.size() << "\n";   // should stay small
    }

    ll answer = 0;
    for (const Piece& p : pieces) {
        if (p.a <= TARGET && TARGET <= p.b) answer = p.m;
    }
    cout << answer << "\n";
}