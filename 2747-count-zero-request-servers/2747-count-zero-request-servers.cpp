class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        // sort logs by time
        sort(logs.begin(), logs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        // process queries in increasing order, remembering original positions
        int m = queries.size();
        vector<int> order(m);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return queries[a] < queries[b];
        });

        vector<int> cnt(n + 1, 0);
        int active = 0;            // servers with at least one request in the window
        int L = 0, R = 0;          // window is logs[L..R-1]
        int total = logs.size();
        vector<int> ans(m);

        for (int idx : order) {
            int q = queries[idx];

            // add logs with time <= q
            while (R < total && logs[R][1] <= q) {
                if (cnt[logs[R][0]]++ == 0) active++;
                R++;
            }
            // remove logs with time < q - x
            while (L < R && logs[L][1] < q - x) {
                if (--cnt[logs[L][0]] == 0) active--;
                L++;
            }
            ans[idx] = n - active;
        }
        return ans;
    }
};