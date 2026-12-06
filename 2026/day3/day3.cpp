#include <bits/stdc++.h>

using namespace std;

int rows = 141;
int cols = 141;
vector<vector<char>> grid;

bool isHash(int row, int col) {
    if (row < 0 || row >= grid.size()) return false;
    if (col < 0 || col >= grid.size()) return false;
    return grid[row][col] == '#';
}

int main() {
    
    string s;
    while (cin >> s) {
        vector<char> tmp;
        for (int i = 0; i < s.length(); i++) {
            tmp.push_back(s[i]);
        }
        grid.push_back(tmp);
    }

    int total = 0;
    for (int row = 0; row < grid.size(); row++) {
        for (int col = 0; col < grid[row].size(); col++) {
            if (grid[row][col] == '#') {
                for (int dr = 0; dr < grid.size(); dr++) {
                    for (int dc = 1; dc < grid.size(); dc++) {
                        if (
                            isHash(row + dr, col + dc) &&
                            isHash(row - dc, col + dr) &&
                            isHash(row + dr - dc, col + dc + dr)) {
                                total++;
                            }
                    }
                }
            }
        }
    }
    cout << total;

}