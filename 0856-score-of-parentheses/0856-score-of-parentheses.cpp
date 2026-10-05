class Solution {
public:
    int scoreOfParentheses(string s) {
        stack<int> st;
        st.push(0);

        for (char ch : s) {
            if (ch == '(') {
                st.push(0);
            }
            else {
                int inside = st.top();
                st.pop();

                if (inside == 0) {
                    // "()"
                    inside = 1;
                }
                else {
                    // "(A)"
                    inside = 2 * inside;
                }

                st.top() += inside;
            }
        }

        return st.top();
    }
};