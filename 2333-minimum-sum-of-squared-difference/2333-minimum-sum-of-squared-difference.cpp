class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2,
                               int k1, int k2) {
        int n = nums1.size();
        vector<int> diff(n);

        long long k = 1LL * k1 + k2;
        long long total = 0;

        for (int i = 0; i < n; i++) {
            diff[i] = abs(nums1[i] - nums2[i]);
            total += diff[i];
        }

        if (total <= k) return 0;

        int low = 0, high = 100000;

        // Find the smallest maximum difference
        // achievable using at most k operations.
        while (low < high) {
            int mid = low + (high - low) / 2;
            long long need = 0;

            for (int d : diff) {
                if (d > mid) {
                    need += d - mid;
                }
            }

            if (need <= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        int limit = low;
        long long ans = 0;
        long long used = 0;

        // Reduce every difference above limit to limit.
        for (int d : diff) {
            if (d > limit) {
                used += d - limit;
                d = limit;
            }
            ans += 1LL * d * d;
        }

        // Use remaining operations to reduce some values
        // from limit to limit - 1.
        long long remaining = k - used;

        ans -= remaining * (2LL * limit - 1);

        return ans;
    }
};