class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int s = nums[0];
        long long best = LLONG_MAX;

        bool asc = true, desc = true;
        for (int i = 0; i < n; i++) {
            if (nums[i] != (s + i) % n) asc = false;
            if (nums[i] != ((s - i) % n + n) % n) desc = false;
        }

        if (asc) {
            best = (s == 0) ? 0 : min(n - s, s + 2);
        }
        if (desc) {
            int t = (s + 1) % n;
            int cost = (t == 0) ? 1 : min(t, n - t) + 1;
            best = min(best, (long long)cost);
        }

        return best == LLONG_MAX ? -1 : (int)best;
    }
};