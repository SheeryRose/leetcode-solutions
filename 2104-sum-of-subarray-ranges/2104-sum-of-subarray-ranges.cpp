
class Solution {
    long long sumMax(const vector<int>& a) {
        int n = a.size();
        vector<int> left(n), right(n);
        stack<int> st;

        // previous strictly greater element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && a[st.top()] <= a[i]) st.pop();
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();

        // next greater-or-equal element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && a[st.top()] < a[i]) st.pop();
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; i++)
            total += (long long)a[i] * (i - left[i]) * (right[i] - i);
        return total;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        vector<int> neg(nums.size());
        for (size_t i = 0; i < nums.size(); i++) neg[i] = -nums[i];
        return sumMax(nums) + sumMax(neg);
    }
};