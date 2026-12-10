class Solution {
public:
    vector<string> braceExpansionII(string expression) {
        set<string> words = go(expression);
        return vector<string>(words.begin(), words.end());
    }

private:
    // An expression is a UNION of alternatives, and each alternative is a
    // PRODUCT of factors. One left-to-right pass carries both.
    set<string> go(string s) {
        set<string> un, prod{""};
        for (int i = 0, j; i < (int)s.size(); i = j) {
            j = i + 1;
            if (s[i] == ',') {                  // one alternative ends here
                un.insert(prod.begin(), prod.end());
                prod = {""};
                continue;
            }
            set<string> factor{string(1, s[i])};
            if (s[i] == '{') {                  // count to the matching brace
                for (int d = 1; d; ++j) d += (s[j] == '{') - (s[j] == '}');
                factor = go(s.substr(i + 1, j - i - 2));
            }
            set<string> next;                   // prod x factor
            for (auto& a : prod) for (auto& b : factor) next.insert(a + b);
            prod = next;
        }
        un.insert(prod.begin(), prod.end());    // fold in the last alternative
        return un;
    }
};
