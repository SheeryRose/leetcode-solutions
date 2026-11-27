
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // g[i] = number of j != i with factor_i dividing factor_j
        vector<int> g(n, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j && items[j][0] % items[i][0] == 0)
                    g[i]++;

        vector<int> dp(budget + 1, 0);   // dp[b] = max copies with cost <= b

        // 0/1 pass: first copy of each item, value 1 + g[i]
        for (int i = 0; i < n; i++) {
            int p = items[i][1];
            for (int b = budget; b >= p; b--)
                dp[b] = max(dp[b], dp[b - p] + 1 + g[i]);
        }

        // unbounded pass: extra copies, value 1
        for (int i = 0; i < n; i++) {
            int p = items[i][1];
            for (int b = p; b <= budget; b++)
                dp[b] = max(dp[b], dp[b - p] + 1);
        }

        return dp[budget];
    }
};