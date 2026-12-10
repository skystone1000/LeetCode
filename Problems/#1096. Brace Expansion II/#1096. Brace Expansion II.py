class Solution:
    def braceExpansionII(self, expression: str) -> list[str]:
        def go(s: str) -> set[str]:
            # An expression is a UNION of alternatives, and each alternative is
            # a PRODUCT of factors. One left-to-right pass carries both.
            union, product = set(), {""}
            i = 0
            while i < len(s):
                j = i + 1
                if s[i] == ",":            # this level's comma ends one alternative
                    union |= product
                    product = {""}
                    i = j
                    continue
                if s[i] == "{":            # count to the matching brace, then recurse
                    depth = 1
                    while depth:
                        depth += (s[j] == "{") - (s[j] == "}")
                        j += 1
                    factor = go(s[i + 1 : j - 1])
                else:
                    factor = {s[i]}        # a letter is a one-word set
                product = {a + b for a in product for b in factor}
                i = j
            return union | product         # fold in the last alternative

        return sorted(go(expression))
