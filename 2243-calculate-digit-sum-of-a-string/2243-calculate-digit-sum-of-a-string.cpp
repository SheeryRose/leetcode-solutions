class Solution {
public:
    string digitSum(string s, int k) {
        while ((int)s.size() > k) {
            string next;
            for (size_t i = 0; i < s.size(); i += k) {
                int sum = 0;
                for (size_t j = i; j < s.size() && j < i + k; j++)
                    sum += s[j] - '0';
                next += to_string(sum);
            }
            s = next;
        }
        return s;
    }
};