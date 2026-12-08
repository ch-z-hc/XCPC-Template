/*
杜教筛求 1 ~ n 的欧拉函数和与莫比乌斯函数和。limit 取约 N^(2/3) 时时间 O(N^(2/3))。
mod = 0 表示不取模（n <= 4e9 时结果放入 ll）；mod > 0 时结果对 mod 取模（支持 n 达 10^11+）。
*/

struct DuJiao {
    int limit = 0;
    ll mod = 0;
    V < ll > sp, sm;
    unordered_map < ll, ll > mp, mm;

    ll norm(__int128_t x) {
        if (!mod) return x;
        x %= mod;
        return x < 0 ? x + mod : x;
    }

    void init(int n, ll mod_ = 0) {
        limit = n; mod = mod_;
        sp.assign(n + 1, 0); sm.assign(n + 1, 0);
        mp.clear(); mm.clear();
        V < int > prime;
        if (!n) return;
        sp[1] = sm[1] = 1;
        for (int i = 2; i <= n; i ++) {
            if (!sp[i]) { prime.push_back(i); sp[i] = i - 1; sm[i] = -1; }
            for (int p : prime) {
                if (1ll * i * p > n) break;
                int x = i * p;
                if (i % p == 0) { sp[x] = sp[i] * p; sm[x] = 0; break; }
                sp[x] = sp[i] * (p - 1); sm[x] = -sm[i];
            }
        }
        for (int i = 1; i <= n; i ++) {
            sp[i] = norm((__int128_t)sp[i - 1] + sp[i]);
            sm[i] = norm((__int128_t)sm[i - 1] + sm[i]);
        }
    }

    ll phi(ll n) {
        if (n <= limit) return sp[n];
        auto it = mp.find(n);
        if (it != mp.end()) return it->se;
        ll a = n % 2 ? n : n / 2, b = n % 2 ? (n + 1) / 2 : n + 1;
        ll ans = mod ? norm((__int128_t)a * b) : a * b;
        for (ll l = 2, r; l <= n; l = r + 1) {
            r = n / (n / l);
            ll cnt = mod ? (r - l + 1) % mod : (r - l + 1);
            ans = norm(ans - (__int128_t)cnt * phi(n / l));
        }
        return mp[n] = ans;
    }

    ll mu(ll n) {
        if (n <= limit) return sm[n];
        auto it = mm.find(n);
        if (it != mm.end()) return it->se;
        ll ans = norm(1);
        for (ll l = 2, r; l <= n; l = r + 1) {
            r = n / (n / l);
            ll cnt = mod ? (r - l + 1) % mod : (r - l + 1);
            ans = norm(ans - (__int128_t)cnt * mu(n / l));
        }
        return mm[n] = ans;
    }
};

/*
DuJiao d; d.init(2000000);
ll phi_sum = d.phi(n), mu_sum = d.mu(n);
DuJiao dm; dm.init(2000000, 1000000007);
ll phi_mod = dm.phi(10000000000ll);
*/
