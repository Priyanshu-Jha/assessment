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
    color[1] = 1;
    
    bool changed = true;
    while (changed) {
        changed = false;
        vector<pair<int, long long>> updates;
        
        for (int j = 2; j <= n; j++) {
            if (color[j] != 0) continue;
            for (int i = 1; i < j; i++) {
                if (color[i] == 0) continue;
                int g = gcd(a[i], a[j]);
                if (g > 1 && (i + j) % k <= c) {
                    long long new_color = (color[i] + g) % MOD;
                    updates.push_back({j, new_color});
                    break;
                }
            }
        }
        
        for (auto& [pos, col] : updates) {
            if (color[pos] == 0) {
                color[pos] = col;
                changed = true;
            }
        }
    }
    
    long long ans = 0;
    for (int i = 1; i <= n; i++) ans = (ans + color[i]) % MOD;
    cout << ans << "\n";
    
    return 0;
}