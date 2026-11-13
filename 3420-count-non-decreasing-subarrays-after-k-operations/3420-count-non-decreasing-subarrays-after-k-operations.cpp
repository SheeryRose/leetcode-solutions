class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];

        deque<int> d;          // record indices, increasing index, increasing value
        long long S = 0;       // sum of prefix maxima over window [l, r]
        int r = n - 1;
        long long ans = 0;

        for (int l = n - 1; l >= 0; l--) {
            // add l at the front
            while (!d.empty() && nums[d.front()] <= nums[l]) {
                int p = d.front();
                int end = (d.size() > 1) ? d[1] - 1 : r;
                S -= (long long)nums[p] * (end - p + 1);
                d.pop_front();
            }
            int end = d.empty() ? r : d.front() - 1;
            S += (long long)nums[l] * (end - l + 1);
            d.push_front(l);

            // shrink from the right until cost <= k
            while (S - (pre[r + 1] - pre[l]) > k) {
                S -= nums[d.back()];
                if (d.back() == r) d.pop_back();
                r--;
            }
            ans += r - l + 1;
        }
        return ans;
    }
};