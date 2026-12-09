class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        static bool ok[128][128];
        memset(ok, false, sizeof(ok));
        for (auto& m : mappings) ok[(int)m[0]][(int)m[1]] = true;

        int n = s.size(), m = sub.size();
        for (int i = 0; i + m <= n; i++) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                char a = sub[j], b = s[i + j];
                if (a != b && !ok[(int)a][(int)b]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }
};
