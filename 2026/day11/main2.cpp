#include <bits/stdc++.h>

// did not work 



using namespace std;
using ll = long long;

void calc_preimage(ll num, const vector<string> s, set<ll>& res) {
    ll x;
    if (s[3] == "+") { // +
        x = num - stoll(s[4]);
    } else { // -
        x = stoll(s[2]) - num;
    }
    if (s.size() > 5) {
        if (s[7] == "<") {
            if (num >= stoll(s[8])) {
                res.insert(num);
            }
            if (x < stoll(s[8])) {
                res.insert(x);
            }
        } else {
            if (num <= stoll(s[8])) {
                res.insert(num);
            }
            if (x > stoll(s[8])) {
                res.insert(x);
            }
        }
    } else {
        res.insert(x);
    }
}

int main() {

    string s;
    vector<string> cmds;
    while (getline(cin, s)) {
        cmds.push_back(s);
    }
    
    set<ll> sol = {2026};
    for (auto i = cmds.rbegin(); i != cmds.rend(); ++i) {
        istringstream iss(*i);
        vector<string> words;
        string word;
        while (iss >> word) {
            words.push_back(word);
        }
        set<ll> tmp = {};
        for (ll num : sol) {
            calc_preimage(num, words, tmp);
        }
        sol = tmp;
        cerr << sol.size() << "\n";
    }
    
    cout << sol.size() << "\n";

}