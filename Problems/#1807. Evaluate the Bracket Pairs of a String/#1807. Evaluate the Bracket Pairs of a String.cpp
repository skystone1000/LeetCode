class Solution {
public:
    string evaluate(string s, vector<vector<string>>& knowledge) {
        // One hash map first, so a bracketed key costs one lookup, not a scan.
        unordered_map<string, string> val;
        for (auto& kv : knowledge) val[kv[0]] = kv[1];

        string out, key;
        bool inside = false;
        for (char c : s) {
            if (c == '(') {                 // a key starts here
                inside = true;
                key.clear();
            } else if (c == ')') {           // the key is complete: resolve it
                auto it = val.find(key);
                out += (it == val.end() ? "?" : it->second);
                inside = false;
            } else if (inside) {             // still spelling the key
                key += c;
            } else {                         // plain text passes through
                out += c;
            }
        }
        return out;
    }
};
