class Solution {
public:

    set<string> combine(const set<string>& a,
                        const set<string>& b) {

        set<string> result;

        for (const string& x : a) {
            for (const string& y : b) {
                result.insert(x + y);
            }
        }

        return result;
    }

    set<string> parse(string& s, int& i) {

        set<string> result;
        result.insert("");

        while (i < s.size() && s[i] != '}' && s[i] != ',') {

            set<string> current;

            if (s[i] == '{') {
                i++; // skip '{'

                while (true) {
                    set<string> part = parse(s, i);

                    for (const string& x : part) {
                        current.insert(x);
                    }

                    if (s[i] == ',') {
                        i++;
                    } else {
                        break;
                    }
                }

                i++; // skip '}'

            } else {
                current.insert(string(1, s[i]));
                i++;
            }

            result = combine(result, current);
        }

        return result;
    }

    vector<string> braceExpansionII(string expression) {

        int i = 0;

        set<string> answer;

        while (i < expression.size()) {

            set<string> part = parse(expression, i);

            for (const string& s : part) {
                answer.insert(s);
            }

            if (i < expression.size() && expression[i] == ',') {
                i++;
            }
        }

        return vector<string>(answer.begin(), answer.end());
    }
};