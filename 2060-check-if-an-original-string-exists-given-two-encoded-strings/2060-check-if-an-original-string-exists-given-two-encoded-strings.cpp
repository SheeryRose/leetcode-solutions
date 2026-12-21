class Solution {
    string a, b;
    int n1, n2;
    vector<char> failed;  // memo of states already known to fail

    int idx(int i, int j, int diff) {
        return (i * (n2 + 1) + j) * 2001 + (diff + 1000);
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;
        int id = idx(i, j, diff);
        if (failed[id]) return false;

        // expand a number from s1
        if (i < n1 && isdigit(a[i])) {
            int val = 0;
            for (int len = 1; len <= 3 && i + len <= n1 && isdigit(a[i + len - 1]); len++) {
                val = val * 10 + (a[i + len - 1] - '0');
                if (dfs(i + len, j, diff + val)) return true;
            }
        }
        // expand a number from s2
        if (j < n2 && isdigit(b[j])) {
            int val = 0;
            for (int len = 1; len <= 3 && j + len <= n2 && isdigit(b[j + len - 1]); len++) {
                val = val * 10 + (b[j + len - 1] - '0');
                if (dfs(i, j + len, diff - val)) return true;
            }
        }
        // letters
        if (diff > 0 && j < n2 && isalpha(b[j])) {
            if (dfs(i, j + 1, diff - 1)) return true;
        }
        if (diff < 0 && i < n1 && isalpha(a[i])) {
            if (dfs(i + 1, j, diff + 1)) return true;
        }
        if (diff == 0 && i < n1 && j < n2 && isalpha(a[i]) && isalpha(b[j]) && a[i] == b[j]) {
            if (dfs(i + 1, j + 1, 0)) return true;
        }

        failed[id] = 1;
        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        n1 = a.size();
        n2 = b.size();
        failed.assign((size_t)(n1 + 1) * (n2 + 1) * 2001, 0);
        return dfs(0, 0, 0);
    }
};