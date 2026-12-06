#include <bits/stdc++.h>
using namespace std;


int main() {

    unordered_map<int, int> mp;
    int x;
    while (cin >> x) {
        mp[x]++;
    }

    int top1_freq = INT_MAX, top1 = -1;
    int top2_freq = INT_MAX, top2 = -1;
    int top3_freq = INT_MAX, top3 = -1;

    for (const auto& [key, value] : mp) {
        if (value < top1_freq) {
            top1_freq = value;
            top1 = key;
        }
    }

    mp.erase(top1);

    for (const auto& [key, value] : mp) {
        if (value < top2_freq) {
            top2_freq = value;
            top2 = key;
        }
    }

    mp.erase(top2);

    
    for (const auto& [key, value] : mp) {
        if (value < top3_freq) {
            top3_freq = value;
            top3 = key;
        }
    }

    cout << top1*top2*top3 << endl;
}
