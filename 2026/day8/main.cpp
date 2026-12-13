#include <bits/stdc++.h>

using namespace std;

int main() {
    string seed;
    string tmp;
    int start;
    int length;
    cin >> seed >> start >> length;
    start += 100000000000000;
    
    int step = 1;
    while (seed.length() <= start + length) {
        for (int i = step - 1; i < step + step - 1; i++) {
            tmp += seed[i];
        }
        reverse(tmp.begin(), tmp.end());
        seed += tmp;
        tmp = "";
        step += 1;
    }
    string res;
    for (int i = start-1; i < start + length-1; i++) {
        res += seed[i];
    }
    cout << res << "\n";

}