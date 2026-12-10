class Solution {
    public List<String> braceExpansionII(String expression) {
        return new ArrayList<>(go(expression));
    }

    // An expression is a UNION of alternatives, and each alternative is a
    // PRODUCT of factors. One left-to-right pass carries both.
    private TreeSet<String> go(String s) {
        TreeSet<String> union = new TreeSet<>();
        TreeSet<String> product = new TreeSet<>();
        product.add("");
        for (int i = 0, j = 0; i < s.length(); i = j) {
            j = i + 1;
            if (s.charAt(i) == ',') {           // one alternative ends here
                union.addAll(product);
                product = new TreeSet<>();
                product.add("");
                continue;
            }
            TreeSet<String> factor = new TreeSet<>();
            if (s.charAt(i) == '{') {           // count to the matching brace
                int depth = 1;
                while (depth != 0) {
                    if (s.charAt(j) == '{') depth++;
                    else if (s.charAt(j) == '}') depth--;
                    j++;
                }
                factor = go(s.substring(i + 1, j - 1));
            } else {
                factor.add(s.substring(i, i + 1));
            }
            TreeSet<String> next = new TreeSet<>();
            for (String a : product)
                for (String b : factor) next.add(a + b);
            product = next;
        }
        union.addAll(product);                  // fold in the last alternative
        return union;
    }
}
