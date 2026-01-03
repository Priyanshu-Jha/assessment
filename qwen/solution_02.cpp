// Qwen Attempt 2: Wrong GCD handling
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, k, c;
    cin >> n >> k >> c;
    
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    
    vector<long long> color(n + 1, 0);
    vector<bool> colored(n + 1, false);
    
    queue<int> q;
    color[1] = 1;
    colored[1] = true;
    q.push(1);
    
    while (!q.empty()) {
        int i = q.front();
        q.pop();
        
        for (int j = i + 1; j <= n; j++) {
            if (colored[j]) continue;
            int g = gcd(a[i], a[j]);
            if (g > 1 && (i + j) % k <= c) {
                int wrong_g = gcd(a[1], a[j]);
                color[j] = (color[i] + wrong_g) % MOD;
                colored[j] = true;
                q.push(j);
            }
        }
    }
    
    long long ans = 0;
    for (int i = 1; i <= n; i++) ans = (ans + color[i]) % MOD;
    cout << ans << "\n";
    
    return 0;
}