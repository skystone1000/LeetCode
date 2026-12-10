class Solution {
    public String evaluate(String s, List<List<String>> knowledge) {
        // One hash map first, so a bracketed key costs one lookup, not a scan.
        Map<String, String> val = new HashMap<>();
        for (List<String> kv : knowledge) val.put(kv.get(0), kv.get(1));

        StringBuilder out = new StringBuilder();
        StringBuilder key = new StringBuilder();
        boolean inside = false;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '(') {                  // a key starts here
                inside = true;
                key.setLength(0);
            } else if (c == ')') {            // the key is complete: resolve it
                out.append(val.getOrDefault(key.toString(), "?"));
                inside = false;
            } else if (inside) {              // still spelling the key
                key.append(c);
            } else {                          // plain text passes through
                out.append(c);
            }
        }
        return out.toString();
    }
}
