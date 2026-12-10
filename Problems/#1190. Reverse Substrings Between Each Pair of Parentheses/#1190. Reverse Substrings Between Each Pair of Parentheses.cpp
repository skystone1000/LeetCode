class Solution {
public:
    string reverseParentheses(string s) {
        int n = s.size();
        vector<int> mate(n);                  // mate[i] = index of the bracket matching i
        stack<int> st;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '(') st.push(i);
            else if (s[i] == ')') {           // closes the newest unclosed '('
                int j = st.top(); st.pop();
                mate[i] = j; mate[j] = i;
            }
        }
        string out;
        for (int i = 0, d = 1; i < n; i += d) {
            if (s[i] == '(' || s[i] == ')') { // step through the pair, then turn round
                i = mate[i];
                d = -d;
            } else out += s[i];
        }
        return out;
    }
};
