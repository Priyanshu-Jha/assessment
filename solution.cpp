#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXA = 1e6 + 5;

int spf[MAXA];

void computeSPF() {
    for (int i = 0; i < MAXA; i++) spf[i] = i;
    for (int i = 2; i * i < MAXA; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j < MAXA; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

vector<int> getPrimeFactors(int x) {
    vector<int> factors;
    while (x > 1) {
        int p = spf[x];
        factors.push_back(p);
        while (x % p == 0) x /= p;
    }
    return factors;
}

int gcd(int a, int b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    computeSPF();
    
    int n, k, c;
    cin >> n >> k >> c;
    
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    
    map<int, set<int>> primeToPositions;
    vector<vector<int>> positionPrimes(n + 1);
    
    for (int i = 1; i <= n; i++) {
        positionPrimes[i] = getPrimeFactors(a[i]);
        for (int p : positionPrimes[i]) primeToPositions[p].insert(i);
    }
    
    vector<long long> color(n + 1, 0);
    vector<bool> colored(n + 1, false);
    
    queue<int> q;
    color[1] = 1;
    colored[1] = true;
    q.push(1);
    
    for (int p : positionPrimes[1]) primeToPositions[p].erase(1);
    
    while (!q.empty()) {
        int i = q.front();
        q.pop();
        
        set<int> candidates;
        for (int p : positionPrimes[i]) {
            for (int j : primeToPositions[p]) {
                if (j > i && !colored[j]) candidates.insert(j);
            }
        }
        
        for (int j : candidates) {
            if (colored[j]) continue;
            if ((i + j) % k > c) continue;
            int g = gcd(a[i], a[j]);
            if (g <= 1) continue;
            
            color[j] = (color[i] + g) % MOD;
            colored[j] = true;
            q.push(j);
            
            for (int p : positionPrimes[j]) primeToPositions[p].erase(j);
        }
    }
    
    long long ans = 0;
    for (int i = 1; i <= n; i++) ans = (ans + color[i]) % MOD;
    cout << ans << "\n";
    
    return 0;
}