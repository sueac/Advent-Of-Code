#include <bits/stdc++.h>

using namespace std;

string seed;
long long start;
long long length;


long long source(long long p) {
    long long k = 0;
    while ((seed.length() + k*(k+1)/2) <= p) { 
        k+=1;
    }
    long long blockStart = seed.length() + (k-1)*k/2;
    long long offset = p - blockStart;
    return 2*k -2 - offset;
}


char letterAt(long long p) {
    while (p >= seed.length()) {
        p = source(p);
    }
    return seed[p];
}

int main() {
    
    cin >> seed >> start >> length;

    start += 100000000000000;

    for (long long i = 0; i < length; i++) {
        cout << letterAt(start + i - 1);
    }

}