class Solution:
    def evaluate(self, s: str, knowledge: list[list[str]]) -> str:
        # One hash map first, so a bracketed key costs one lookup, not a scan.
        val = dict(knowledge)
        out, key, inside = [], [], False
        for c in s:
            if c == "(":               # a key starts here
                inside, key = True, []
            elif c == ")":             # the key is complete: resolve it
                out.append(val.get("".join(key), "?"))
                inside = False
            elif inside:               # still spelling the key
                key.append(c)
            else:                      # plain text passes through
                out.append(c)
        return "".join(out)
