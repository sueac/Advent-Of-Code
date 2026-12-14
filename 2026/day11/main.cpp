#include <bits/stdc++.h>

using namespace std;

int main() {
    long long acc = 412;
    string line;
    long long operand;
    bool pass;
    while(getline(cin, line)) {

        istringstream iss(line);
        vector<string> words;
        string word;
        while (iss >> word) {
            words.push_back(word);
        }
        pass = true;
        if (words.size() > 5) {
            if (words[7] == "<") {
                pass = acc < stoll(words[8]);
            } else {
                pass = acc > stoll(words[8]);
            }
        }
        if (pass) {
            if (words[3] == "+") {
                acc += stoll(words[4]);
            } else {
                acc = stoll(words[2])- acc;
            }
        }
    }
    cout << acc;
}