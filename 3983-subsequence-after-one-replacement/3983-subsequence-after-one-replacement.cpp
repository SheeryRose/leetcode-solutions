class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = INT_MAX;

        // pre[i]: number of chars of t consumed after greedily matching s[0..i-1] from the left
        vector<int> pre(n + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }

        // s is already a subsequence, no replacement needed
        if (pre[n] != INF) return true;

        // suf[i]: start index in t of the greedy right-to-left match of s[i..], or -1 if impossible
        vector<int> suf(n + 1, -1);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        // replace s[i]: need a free character of t strictly between the two matched parts
        for (int i = 0; i < n; i++) {
            if (pre[i] == INF) break;
            if (suf[i + 1] == -1) continue;
            if (pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};