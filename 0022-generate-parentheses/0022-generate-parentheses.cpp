class Solution {
public:

    void backtrack(int n, int open, int close,
                   string current, vector<string>& ans) {

        // We have used all 2*n brackets
        if (current.size() == 2 * n) {
            ans.push_back(current);
            return;
        }

        // We can add '(' if we haven't used all n
        if (open < n) {
            backtrack(n, open + 1, close,
                      current + '(', ans);
        }

        // We can add ')' only when there is an
        // unmatched '('
        if (close < open) {
            backtrack(n, open, close + 1,
                      current + ')', ans);
        }
    }

    vector<string> generateParenthesis(int n) {

        vector<string> ans;

        backtrack(n, 0, 0, "", ans);

        return ans;
    }
};