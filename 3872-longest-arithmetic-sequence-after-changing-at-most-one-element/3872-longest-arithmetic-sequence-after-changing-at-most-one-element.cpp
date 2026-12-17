class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);

        L[1] = 2;
        for (int i = 2; i < n; i++)
            L[i] = (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;

        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--)
            R[i] = (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;

        int ans = 0;
        for (int i = 0; i < n; i++) ans = max(ans, L[i]);

        for (int i = 0; i < n; i++) {
            if (i >= 1) ans = max(ans, L[i - 1] + 1);
            if (i <= n - 2) ans = max(ans, R[i + 1] + 1);
        }

        for (int p = 1; p <= n - 2; p++) {
            bool hasL = p >= 2;
            bool hasR = p + 1 <= n - 2;
            long long gap = (long long)nums[p + 1] - nums[p - 1];

            if (hasL) {
                long long dl = nums[p - 1] - nums[p - 2];
                if (gap == 2 * dl) {
                    int rightLen = 1;
                    if (hasR && nums[p + 2] - nums[p + 1] == dl) rightLen = R[p + 1];
                    ans = max(ans, L[p - 1] + 1 + rightLen);
                }
            }
            if (hasR) {
                long long dr = nums[p + 2] - nums[p + 1];
                if (gap == 2 * dr) {
                    int leftLen = 1;
                    if (hasL && nums[p - 1] - nums[p - 2] == dr) leftLen = L[p - 1];
                    ans = max(ans, leftLen + 1 + R[p + 1]);
                }
            }
        }
        return ans;
    }
};