#include <bits/stdc++.h>
using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

int main(int argc, char* argv[]) {
    int test_type = argc > 1 ? atoi(argv[1]) : 0;
    
    int n, k, c;
    vector<int> a;
    
    if (test_type == 0) {
        n = randint(5, 20);
        k = randint(1, n);
        c = randint(0, k - 1);
        a.resize(n);
        for (int i = 0; i < n; i++) a[i] = randint(1, 100);
    } else if (test_type == 1) {
        n = randint(100000, 200000);
        k = randint(1, n);
        c = randint(0, k - 1);
        a.resize(n);
        for (int i = 0; i < n; i++) a[i] = randint(1, 1000000);
    }
    
    cout << n << " " << k << " " << c << "\n";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? " " : "\n");
    
    return 0;
}