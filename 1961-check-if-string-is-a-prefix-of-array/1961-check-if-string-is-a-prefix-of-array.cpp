class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int pos = 0;
        int n = s.size();
        for (const string& w : words) {
            int len = w.size();
            if (pos + len > n) return false;
            if (s.compare(pos, len, w) != 0) return false;
            pos += len;
            if (pos == n) return true;
        }
        return false;
    }
};