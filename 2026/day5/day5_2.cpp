#include <bits/stdc++.h>

using namespace std;

vector<int> elems = {1, 2, 3, 4, 5, 6, 7, 8, 9};
vector<int> cur;   

//[*9] [0->5] [1->9] [*6] [9] [/2] [6] [oct] [bksp]

//[*9]
void op1(string& s) {
    int tmp = stoi(s);
    if (to_string(tmp*9).length() <= 4) {
        s = to_string(tmp*9);
    }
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
    if (to_string(tmp*6).length() <= 4) {
        s = to_string(tmp*6);
    }
}

//[9]
void op5(string& s) {
    if (s == "0") {
        s = "9";
    }
    else if (s.length() <= 3) {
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
    else if (s.length() <= 3) {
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
    if (tmp.length() <= 4) {
        s = tmp;
    }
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
    vector<void(*)(string&)> ops = {op1, op2, op3, op4, op5, op6, op7, op8, op9};

    const int MAX_STEPS = INT_MAX;
    vector<bool> seen(10000, false);
    queue<int> q;

    seen[0] = true;
    q.push(0);

    for (int step = 0; step < MAX_STEPS && !q.empty(); step++) {
        int ringSize = q.size();
        for (int i = 0; i < ringSize; i++) {
            int n = q.front(); q.pop();
            for (auto op : ops) {
                string s = to_string(n);
                op(s);
                int m = stoi(s);
                if (!seen[m]) {
                    seen[m] = true;
                    q.push(m);
                }
            }
        }
    }

    int sum = 0;
    for (int i = 0; i < seen.size(); i++) {
        if (seen[i] == true) {
            sum += i;
        }
    }

    cout << sum;

}



