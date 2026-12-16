#include <bits/stdc++.h>

using namespace std;

enum class State { at, from, between };

tuple<int, int> to_tuple(string s) {
    std::istringstream ss(s);
    std::string token;
    std::vector<int> items;

    while (std::getline(ss, token, ',')) {
        items.push_back(stoi(token));
    }
    return {items[0], items[1]};
}

tuple<string, int, int> to_tuple(string n, string s) {
    std::istringstream ss(s);
    std::string token;
    std::vector<int> items;

    while (std::getline(ss, token, ',')) {
        items.push_back(stoi(token));
    }
    return {n, items[0], items[1]};
}

int main() {

    map<string, tuple<int, int> > known;
    map<string, tuple<string, int, int> > to_discover_from;
    map<string, tuple<string, string> > to_discover_between;
    string line;
    while(getline(cin, line)) {
        istringstream iss(line);
        vector<string> words;
        string word;
        while (iss >> word) {
            words.push_back(word);
        }
        string location;
        tuple<int, int> coord;
        string from; 

        State state;
        location = words[0];
        if (words.size() == 4) {
            state = State::at;
        } else if (words.size() == 5) {
            state = State::from;
        } else {
            state = State::between;
        }
        
        if (state == State::at) {
            known[location] = to_tuple(words[3]);
        } else if (state == State::from) {
            to_discover_from[location] = to_tuple(words[4], words[2]);
        } else {
            to_discover_between[location] = make_tuple(words[3], words[5]);
        }
    }

    while (!to_discover_between.empty() || !to_discover_from.empty()) {
        bool pass = false;
        for (auto it = to_discover_from.begin(); it != to_discover_from.end(); ) {   // no ++it here
            const string& name = it->first;
            auto [ref, dx, dy] = it->second;

            auto s = known.find(ref);
            if (s != known.end()) {
                pass = true;
                known[name] = make_tuple(dx + get<0>(s->second), dy + get<1>(s->second));
                it = to_discover_from.erase(it);   // erase returns the next valid iterator
            } else {
                ++it;                              // not resolved: move on normally
            }
        }
        for (auto it = to_discover_between.begin(); it != to_discover_between.end(); ) {   // no ++it here
            const string& name = it->first;
            auto [a, b] = it->second;

            auto a_k = known.find(a);
            auto b_k = known.find(b);
            if (a_k != known.end() && b_k != known.end()) {
                pass = true;
                known[name] = make_tuple((get<0>(a_k->second) + get<0>(b_k->second))/2, (get<1>(a_k->second) + get<1>(b_k->second))/2);
                it = to_discover_between.erase(it);
            } else {
                ++it;
            }
        }
        if (!pass) {
            break;
        }
    }

    // for (const auto& [name, t] : known) {
    //     auto [x, y] = t;
    //     cout << name << " = (" << x << ", " << y << ")\n";
    // }

    // for (const auto& [name, t] : to_discover_from) {
    //     auto [ref, dx, dy] = t;
    //     cout << name << " = " << ref << " + (" << dx << ", " << dy << ")\n";
    // }

    // for (const auto& [name, t] : to_discover_between) {
    //     auto [a, b] = t;
    //     cout << name << " = between " << a << " and " << b << "\n";
    // }
    cout << get<0>(known.find("NBG")->second) << " " << get<1>(known.find("NBG")->second);
}