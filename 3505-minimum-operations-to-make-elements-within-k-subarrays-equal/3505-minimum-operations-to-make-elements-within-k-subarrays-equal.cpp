class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        const long long INF = (long long)4e18;

        // cost[s] = min ops to make nums[s..s+x-1] all equal
        vector<long long> cost(n - x + 1, 0);
        multiset<int> lo, hi;
        long long sLo = 0, sHi = 0;
        int loSize = (x + 1) / 2;

        auto rebalance = [&]() {
            while ((int)lo.size() > loSize) {
                auto it = prev(lo.end());
                sLo -= *it; sHi += *it;
                hi.insert(*it);
                lo.erase(it);
            }
            while ((int)lo.size() < loSize && !hi.empty()) {
                auto it = hi.begin();
                sHi -= *it; sLo += *it;
                lo.insert(*it);
                hi.erase(it);
            }
        };
        auto add = [&](int v) {
            if (lo.empty() || v <= *lo.rbegin()) { lo.insert(v); sLo += v; }
            else { hi.insert(v); sHi += v; }
            rebalance();
        };
        auto remove = [&](int v) {
            if (v <= *lo.rbegin()) { lo.erase(lo.find(v)); sLo -= v; }
            else { hi.erase(hi.find(v)); sHi -= v; }
            rebalance();
        };

        for (int i = 0; i < n; i++) {
            add(nums[i]);
            if (i >= x) remove(nums[i - x]);
            if (i >= x - 1) {
                long long m = *lo.rbegin();
                cost[i - x + 1] = m * (long long)lo.size() - sLo
                                + sHi - m * (long long)hi.size();
            }
        }

        // dp over number of chosen windows
        vector<long long> prev(n + 1, 0), cur(n + 1, INF);
        for (int j = 1; j <= k; j++) {
            fill(cur.begin(), cur.end(), INF);
            for (int i = j * x; i <= n; i++) {
                long long best = cur[i - 1];
                if (prev[i - x] < INF)
                    best = min(best, prev[i - x] + cost[i - x]);
                cur[i] = best;
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};