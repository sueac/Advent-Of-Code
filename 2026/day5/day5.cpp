#include <bits/stdc++.h>

using namespace std;

vector<int> elems = {1, 2, 3, 4, 5, 6, 7, 8, 9};
vector<int> cur;   

//[*9] [0->5] [1->9] [*6] [9] [/2] [6] [oct] [bksp]

//[*9]
void op1(string& s) {
    int tmp = stoi(s);
    s = to_string(tmp*9);
}

//[0->5]
void op2(string& s) {
    for (auto& c : s) {
        if (c == '0') {
            c = '5';
        }
    }
}

//[1->9]
void op3(string& s) {
    for (auto& c : s) {
        if (c == '1') {
            c = '9';
        }
    }
}

//[*6]
void op4(string& s) {
    int tmp = stoi(s);
    s = to_string(tmp*6);
}

//[9]
void op5(string& s) {
    if (s == "0") {
        s = "9";
    }
    else {
        s += "9";
    }
}

//[/2]
void op6(string& s) {
    int tmp = stoi(s);
    s = to_string(tmp/2);
}


void op7(string& s) {
    if (s == "0") {
        s = "6";
    }
    else {
        s += "6";
    }
}

//[oct]
void op8(string& s) {
    string tmp = "";
    int s_int = stoi(s);
    if (s_int == 0) { s = "0"; return; }
    while (s_int > 0) {
        tmp += char('0' + s_int % 8);
        s_int /= 8;
    }
    reverse(tmp.begin(), tmp.end());
    s = tmp;
}

//[bksp]
void op9(string& s) {
    s.pop_back();
    if (s.empty()) s = "0";
}

void gen(int k, string& res) {

    if ((int)cur.size() == k) {
        for (int x : cur) res += to_string(x);
        res += ',';
        return;
    }
    for (int x : elems) {
        cur.push_back(x);
        gen(k, res);
        cur.pop_back();
    }
}



int main() {

    string num = "0";

    unordered_map<int, int> seen;
    
    seen[0]++;

    string sequence = "";

    gen(3,sequence);

    for (int i = 0; i < sequence.length(); i++) {
        switch (sequence[i]) {
            case ',':
                seen[stoi(num)]++;
                num = "0";
                break;
            case '1':
                seen[stoi(num)]++;
                op1(num);
                break;
            case '2':
                seen[stoi(num)]++;
                op2(num);
                break;
            case '3':
                seen[stoi(num)]++;
                op3(num);
                break;
            case '4':
                seen[stoi(num)]++;
                op4(num);
                break;
            case '5':
                seen[stoi(num)]++;
                op5(num);
                break;
            case '6':
                seen[stoi(num)]++;
                op6(num);
                break;
            case '7':
                seen[stoi(num)]++;
                op7(num);
                break;
            case '8':
                seen[stoi(num)]++;
                op8(num);
                break;
            case '9':
                seen[stoi(num)]++;
                op9(num);
                break;
        }
    }

    int sum = 0;
    for (auto& [key, value] : seen) {
        sum += key;
    }

    cout << sum;
}



