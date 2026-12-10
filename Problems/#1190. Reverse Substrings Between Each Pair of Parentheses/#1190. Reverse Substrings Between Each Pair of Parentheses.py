class Solution:
    def reverseParentheses(self, s: str) -> str:
        n = len(s)
        mate = [0] * n                    # mate[i] = index of the bracket matching i
        st = []
        for i, c in enumerate(s):
            if c == "(":
                st.append(i)
            elif c == ")":
                j = st.pop()              # closes the newest unclosed '('
                mate[i], mate[j] = j, i
        out, i, d = [], 0, 1              # d is the reading direction, +1 or -1
        while i < n:
            if s[i] in "()":              # step through the pair, then turn round
                i = mate[i]
                d = -d
            else:
                out.append(s[i])
            i += d
        return "".join(out)
