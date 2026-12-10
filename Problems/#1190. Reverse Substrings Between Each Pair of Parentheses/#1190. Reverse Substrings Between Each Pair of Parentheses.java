class Solution {
    public String reverseParentheses(String s) {
        int n = s.length();
        int[] mate = new int[n];                  // mate[i] = index of the bracket matching i
        Deque<Integer> st = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            char c = s.charAt(i);
            if (c == '(') st.push(i);
            else if (c == ')') {                  // closes the newest unclosed '('
                int j = st.pop();
                mate[i] = j;
                mate[j] = i;
            }
        }
        StringBuilder out = new StringBuilder();
        for (int i = 0, d = 1; i < n; i += d) {
            char c = s.charAt(i);
            if (c == '(' || c == ')') {           // step through the pair, then turn round
                i = mate[i];
                d = -d;
            } else out.append(c);
        }
        return out.toString();
    }
}
