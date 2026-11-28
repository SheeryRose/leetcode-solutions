class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // cnt[f] = number of items with factor f; multSum[f] = items whose factor is a multiple of f
        vector<long long> cnt(n + 1, 0), multSum(n + 1, 0);
        for (auto &it : items) cnt[it[0]]++;
        for (int f = 1; f <= n; f++)
            for (int m = f; m <= n; m += f)
                multSum[f] += cnt[m];

        long long pmin = (long long)4e18;
        for (auto &it : items) pmin = min(pmin, (long long)it[1]);

        // (price, g) sorted by price
        vector<pair<long long, long long>> v;
        v.reserve(n);
        for (auto &it : items) {
            long long g = multSum[it[0]] - 1;
            v.push_back({it[1], g});
        }
        sort(v.begin(), v.end());

        long long R = budget, total = 0;
        for (auto &[p, g] : v) {
            if (p > 2 * pmin) break;
            if (g == 0) continue;
            long long t = min(g, R / p);
            R -= t * p;
            total += 2 * t;
            if (t < g) break;       // can't afford a full block; nothing later is cheaper
        }
        total += R / pmin;           // leftover budget on the cheapest item
        return total;
    }
};