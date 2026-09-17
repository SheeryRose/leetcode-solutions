class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();

        const int INF = 1e9;

        // best[i] = shortest valid subarray ending at or before i
        vector<int> best(n, INF);

        int left = 0;
        long long sum = 0;

        int ans = INF;
        int minLen = INF;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            // Since all elements are positive,
            // shrink the window if sum becomes too large.
            while (sum > target) {
                sum -= arr[left];
                left++;
            }

            // Found a subarray with sum == target
            if (sum == target) {
                int len = right - left + 1;

                // Combine it with the shortest previous
                // non-overlapping subarray.
                if (left > 0 && best[left - 1] != INF) {
                    ans = min(ans, len + best[left - 1]);
                }

                // Keep track of the shortest valid subarray
                // seen so far.
                minLen = min(minLen, len);
            }

            // Store the best subarray up to this index.
            best[right] = minLen;
        }

        return ans == INF ? -1 : ans;
    }
};