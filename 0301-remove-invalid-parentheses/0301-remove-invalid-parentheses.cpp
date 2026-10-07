class Solution {
public:
    unordered_set<string> result;

    void backtrack(string& s, int index,
                   int left, int right,
                   int removeLeft, int removeRight,
                   string current) {

        // Reached the end
        if (index == s.size()) {
            if (removeLeft == 0 &&
                removeRight == 0 &&
                left == right) {
                result.insert(current);
            }
            return;
        }

        char ch = s[index];

        // Option 1: Remove current parenthesis
        if (ch == '(' && removeLeft > 0) {
            backtrack(s, index + 1,
                      left, right,
                      removeLeft - 1, removeRight,
                      current);
        }

        if (ch == ')' && removeRight > 0) {
            backtrack(s, index + 1,
                      left, right,
                      removeLeft, removeRight - 1,
                      current);
        }

        // Option 2: Keep current character

        if (ch != '(' && ch != ')') {
            backtrack(s, index + 1,
                      left, right,
                      removeLeft, removeRight,
                      current + ch);
        }
        else if (ch == '(') {
            backtrack(s, index + 1,
                      left + 1, right,
                      removeLeft, removeRight,
                      current + ch);
        }
        else {
            // ch == ')'
            if (left > right) {
                backtrack(s, index + 1,
                          left, right + 1,
                          removeLeft, removeRight,
                          current + ch);
            }
        }
    }

    vector<string> removeInvalidParentheses(string s) {

        // Find minimum number of removals needed
        int removeLeft = 0;
        int removeRight = 0;

        for (char ch : s) {
            if (ch == '(') {
                removeLeft++;
            }
            else if (ch == ')') {
                if (removeLeft > 0) {
                    removeLeft--;
                }
                else {
                    removeRight++;
                }
            }
        }

        backtrack(s, 0, 0, 0,
                  removeLeft, removeRight, "");

        return vector<string>(result.begin(), result.end());
    }
};