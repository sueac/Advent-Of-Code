#include <bits/stdc++.h>

using namespace std;

vector<string> words(const string& s) {
    istringstream iss(s);
    vector<string> out;
    string w;
    while (iss >> w) out.push_back(w);
    return out;
}

vector<long long> ints(const string& s) {
    vector<long long> out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isdigit(s[i]) || ((s[i] == '-' || s[i] == '+') && i + 1 < s.size() && isdigit(s[i + 1]))) {
            size_t len;
            out.push_back(stoll(s.substr(i), &len));
            i += len - 1;
        }
    }
    return out;

}



int main() {
    map<string, int> id;
    auto col = [&](const string& s) {
        return id.try_emplace(s, (int)id.size()).first->second; 
    };

    vector<vector<pair<int, double>>> terms;
    vector<double> bx, by;

    string line;
    while (getline(cin, line)) {
        auto w = words(line);
        if (w.empty()) {
            continue;
        }
        if (w[2] == "at") {
            auto v = ints(w[3]);
            terms.push_back({{col(w[0]), 1}});
            bx.push_back(v[0]); by.push_back(v[1]);
        } else if (w[2] == "between") {
            terms.push_back({{col(w[0]), 2}, {col(w[3]), -1 }, {col(w[5]), -1 }});
            bx.push_back(0); by.push_back(0);
        } else {
            auto v = ints(w[2]);
            terms.push_back({{col(w[0]),1}, {col(w[4]),-1}});
            bx.push_back(v[0]); by.push_back(v[1]);
        }
    }

    int m = terms.size(), n = id.size();
    vector<vector<double>> M(m, vector<double>(n + 2, 0)); // A | bx | by
    for (int r = 0; r < m; r++) {
        for (auto [c,v] : terms[r]) M[r][c] += v;
        M[r][n] = bx[r];
        M[r][n+1] = by[r];
    }

    vector<int> pivotRow (n, -1);

    int row = 0;

    for (auto c = 0; c < M[0].size(); ++c) {
        if (row >= (int)M.size()) break;
        int r = row;
        for (int i = r + 1; i < M.size(); ++i) {
            if (fabs(M[i][c]) > fabs(M[r][c])) r = i;
        }
        if (fabs(M[r][c]) < 1e-9) continue;
        swap(M[r], M[row]);
        double p = M[row][c];
        for (auto& v : M[row]) v /= p;
        for (int r2 = 0; r2 < (int) M.size(); r2++) {
            if (r2 == row) continue;
            double f = M[r2][c];
            if (fabs(f) < 1e-9) continue;
            for (int j = 0; j < (int) M[r2].size(); ++j) {
                M[r2][j] -= f * M[row][j];
            }
        }
        pivotRow[c] = row;
        row++;
    }

    int x_r = pivotRow[id["X"]];
    cout << M[x_r][n] << " " << M[x_r][n+1];

    // row = 0
// for each column c:
//     find the row r >= row with the largest |M[r][c]|     // partial pivoting, for precision
//     if |M[r][c]| < 1e-9: continue                         // no pivot in this column, c is free
//     swap rows r and row
//     divide row `row` by M[row][c]                         // pivot becomes 1
//     for every other row r2 (above and below):
//         subtract M[r2][c] × row `row` from row r2         // clear the column
//     pivotRow[c] = row
//     row++

    // for (auto i = M.begin(); i != M.end(); ++i) {
    //     for (auto j = i->begin(); j != i->end(); ++j) {
    //         cout << *j << " ";
    //     }
    //     cout << "\n";
    // }

}