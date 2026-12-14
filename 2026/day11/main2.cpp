#include <bits/stdc++.h>

using namespace std;

int main() {

    string s;
    vector<string> cmds;
    while (getline(cin, s)) {
        cmds.push_back(s);
    }
    
    for (auto i = cmds.rbegin(); i != cmds.rend(); ++i) {
        cout << *i << '\n';
    }
    



}