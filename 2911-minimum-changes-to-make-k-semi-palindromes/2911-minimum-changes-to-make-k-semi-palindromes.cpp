class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = s.size();
        const int INF = 1e9;

        // cost[i][j] = min changes to make s[i..j] a semi-palindrome
        vector<vector<int>> cost(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int len = j - i + 1;
                int best = INF;
                for (int d = 1; d < len; d++) {
                    if (len % d != 0) continue;
                    int m = len / d;          // elements per group
                    int changes = 0;
                    for (int r = 0; r < d; r++) {
                        for (int p = 0; p < m / 2; p++) {
                            int a = i + r + p * d;
                            int b = i + r + (m - 1 - p) * d;
                            if (s[a] != s[b]) changes++;
                        }
                    }
                    best = min(best, changes);
                }
                cost[i][j] = best;
            }
        }

        // dp[t][j] = min cost splitting first j chars into t parts
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int t = 1; t <= k; t++) {
            for (int j = t * 2; j <= n; j++) {
                for (int i = (t - 1) * 2; i + 2 <= j; i++) {
                    if (dp[t - 1][i] >= INF || cost[i][j - 1] >= INF) continue;
                    dp[t][j] = min(dp[t][j], dp[t - 1][i] + cost[i][j - 1]);
                }
            }
        }
        return dp[k][n];
    }
};