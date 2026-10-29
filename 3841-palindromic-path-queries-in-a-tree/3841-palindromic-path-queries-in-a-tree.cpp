class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        const int LOG = 17;
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<vector<int>> up(LOG, vector<int>(n, 0));
        vector<int> depth(n, 0), tin(n, 0), tout(n, 0), P0(n, 0), cur(n);
        for (int i = 0; i < n; i++) cur[i] = 1 << (s[i] - 'a');

        // iterative DFS
        int timer = 0;
        vector<pair<int, int>> st;
        st.push_back({0, 0});
        tin[0] = timer++;
        P0[0] = cur[0];
        while (!st.empty()) {
            int v = st.back().first;
            int idx = st.back().second;
            if (idx < (int)adj[v].size()) {
                st.back().second++;
                int w = adj[v][idx];
                if (v != 0 && w == up[0][v]) continue;
                up[0][w] = v;
                depth[w] = depth[v] + 1;
                tin[w] = timer++;
                P0[w] = P0[v] ^ cur[w];
                st.push_back({w, 0});
            } else {
                tout[v] = timer - 1;
                st.pop_back();
            }
        }

        for (int k = 1; k < LOG; k++)
            for (int v = 0; v < n; v++)
                up[k][v] = up[k - 1][up[k - 1][v]];

        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            int diff = depth[a] - depth[b];
            for (int k = 0; k < LOG; k++)
                if (diff >> k & 1) a = up[k][a];
            if (a == b) return a;
            for (int k = LOG - 1; k >= 0; k--) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };

        // BIT with range XOR update, point query
        vector<int> bit(n + 2, 0);
        auto upd = [&](int i, int val) {
            for (i++; i <= n + 1; i += i & -i) bit[i] ^= val;
        };
        auto qry = [&](int i) {
            int r = 0;
            for (i++; i > 0; i -= i & -i) r ^= bit[i];
            return r;
        };

        vector<bool> ans;
        for (auto& q : queries) {
            stringstream ss(q);
            string type;
            ss >> type;
            if (type == "update") {
                int u;
                char c;
                ss >> u >> c;
                int nw = 1 << (c - 'a');
                if (nw != cur[u]) {
                    int delta = cur[u] ^ nw;
                    cur[u] = nw;
                    upd(tin[u], delta);
                    upd(tout[u] + 1, delta);
                }
            } else {
                int u, v;
                ss >> u >> v;
                int l = lca(u, v);
                int pu = P0[u] ^ qry(tin[u]);
                int pv = P0[v] ^ qry(tin[v]);
                int m = pu ^ pv ^ cur[l];
                ans.push_back((m & (m - 1)) == 0);
            }
        }
        return ans;
    }
};