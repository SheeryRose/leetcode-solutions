class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;
        int m = grid.size(), n = grid[0].size();
        vector<vector<array<int, 2>>> cnt(m + 1, vector<array<int, 2>>(n + 1, {0, 0}));

        // the robot starts by standing on (0,0), which is empty
        cnt[0][0][0] = 1;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int r = cnt[i][j][0];
                int d = cnt[i][j][1];

                if (grid[i][j] == 0) {
                    int L = (r + d) % MOD;
                    if (i == m - 1 && j == n - 1) return L;
                    if (j + 1 < n) cnt[i][j + 1][0] = (cnt[i][j + 1][0] + L) % MOD;
                    if (i + 1 < m) cnt[i + 1][j][1] = (cnt[i + 1][j][1] + L) % MOD;
                } else {
                    // mirror: entered moving right -> pushed down
                    if (i + 1 < m) cnt[i + 1][j][1] = (cnt[i + 1][j][1] + r) % MOD;
                    // mirror: entered moving down -> pushed right
                    if (j + 1 < n) cnt[i][j + 1][0] = (cnt[i][j + 1][0] + d) % MOD;
                }
            }
        }
        return 0;
    }
};