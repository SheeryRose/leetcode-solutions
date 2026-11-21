
class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> ch(n);
        for (int i = 1; i < n; i++) ch[parent[i]].push_back(i);

        vector<int> last(26, -1), cand(n, -1), order;
        order.reserve(n);

        // iterative DFS on the original tree
        vector<pair<int,int>> st;   // (node, next child index)
        st.push_back({0, 0});
        cand[0] = last[s[0] - 'a'];
        last[s[0] - 'a'] = 0;
        order.push_back(0);

        while (!st.empty()) {
            auto &top = st.back();
            int x = top.first;
            if (top.second < (int)ch[x].size()) {
                int c = ch[x][top.second++];
                cand[c] = last[s[c] - 'a'];
                last[s[c] - 'a'] = c;
                order.push_back(c);
                st.push_back({c, 0});
            } else {
                last[s[x] - 'a'] = cand[x];   // restore on exit
                st.pop_back();
            }
        }

        // accumulate sizes in reverse preorder
        vector<int> ans(n, 1);
        for (int i = n - 1; i >= 1; i--) {
            int x = order[i];
            int np = (cand[x] == -1) ? parent[x] : cand[x];
            ans[np] += ans[x];
        }
        return ans;
    }
};