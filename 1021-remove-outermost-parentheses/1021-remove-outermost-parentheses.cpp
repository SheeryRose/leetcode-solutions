class Solution {
public:
    string removeOuterParentheses(string s) {
        string ans;
        int depth = 0;

        for (char ch : s) {

            if (ch == '(') {
                // If depth is 0, this is an outermost '('
                if (depth > 0) {
                    ans += ch;
                }

                depth++;
            }
            else {
                depth--;

                // If depth becomes 0, this is an outermost ')'
                if (depth > 0) {
                    ans += ch;
                }
            }
        }

        return ans;
    }
};