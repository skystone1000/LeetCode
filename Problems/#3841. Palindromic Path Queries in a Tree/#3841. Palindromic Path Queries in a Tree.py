# =====================================================================================================
# 3841. Palindromic Path Queries in a Tree
# Difficulty: Hard
# Tags: Array, String, Divide and Conquer, Bit Manipulation, Tree, Depth-First Search, Binary Indexed
# Tree, Segment Tree
# URL: https://leetcode.com/problems/palindromic-path-queries-in-a-tree/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of
# them into LeetCode.
# =====================================================================================================

# -----------------------------------------------------------------------------------------------------
# Approach 1 of 2: Walk Each Path
# Time: O(n * q) Space: O(n)
# -----------------------------------------------------------------------------------------------------
class Solution:
    def palindromePath(self, n: int, edges: list[list[int]], s: str, queries: list[str]) -> list[bool]:
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)
        # root at 0: every node's parent and depth
        parent = [-1] * n
        depth = [0] * n
        stack = [0]
        while stack:
            v = stack.pop()
            for w in adj[v]:
                if w == parent[v]:
                    continue
                parent[w] = v
                depth[w] = depth[v] + 1
                stack.append(w)
        letters = list(s)
        answer = []
        for q in queries:
            parts = q.split()
            if parts[0] == "update":
                letters[int(parts[1])] = parts[2]
                continue
            u = int(parts[1])
            v = int(parts[2])
            # bit b on: letter b seen an odd number of times
            mask = 0
            # step the deeper end up until the two meet
            while u != v:
                if depth[u] >= depth[v]:
                    mask ^= 1 << (ord(letters[u]) - ord("a"))
                    u = parent[u]
                else:
                    mask ^= 1 << (ord(letters[v]) - ord("a"))
                    v = parent[v]
            # the meeting node is on the path too
            mask ^= 1 << (ord(letters[u]) - ord("a"))
            # a palindrome has at most one odd letter
            odd_letters = 0
            for b in range(26):
                if (mask >> b) & 1:
                    odd_letters += 1
            answer.append(odd_letters <= 1)
        return answer

# -----------------------------------------------------------------------------------------------------
# Approach 2 of 2: Root Masks With a Segment Tree (optimal)
# Time: O((n + q) log n) Space: O(n log n)
# -----------------------------------------------------------------------------------------------------
class Solution:
    # XOR delta into every position from l to r
    def update(self, node: int, lo: int, hi: int, l: int, r: int, delta: int) -> None:
        if r < lo or hi < l:
            return
        if l <= lo and hi <= r:
            self.tag[node] ^= delta
            return
        mid = (lo + hi) // 2
        self.update(2 * node, lo, mid, l, r, delta)
        self.update(2 * node + 1, mid + 1, hi, l, r, delta)

    # XOR of the tags on the way down to pos
    def point_value(self, node: int, lo: int, hi: int, pos: int) -> int:
        if lo == hi:
            return self.tag[node]
        mid = (lo + hi) // 2
        if pos <= mid:
            return self.tag[node] ^ self.point_value(2 * node, lo, mid, pos)
        return self.tag[node] ^ self.point_value(2 * node + 1, mid + 1, hi, pos)

    # a node's letter flips the mask of its whole subtree
    def flip_subtree(self, v: int, delta: int) -> None:
        last = self.start[v] + self.size[v] - 1
        self.update(1, 0, self.n - 1, self.start[v], last, delta)

    # parity mask of the letters from the root down to v
    def root_mask(self, v: int) -> int:
        return self.point_value(1, 0, self.n - 1, self.start[v])

    def lca(self, u: int, v: int) -> int:
        up = self.up
        depth = self.depth
        if depth[u] < depth[v]:
            u, v = v, u
        # lift u up to v's depth
        for k in range(16, -1, -1):
            if depth[u] - (1 << k) >= depth[v]:
                u = up[k][u]
        if u == v:
            return u
        # lift both while their ancestors differ
        for k in range(16, -1, -1):
            if up[k][u] != up[k][v]:
                u = up[k][u]
                v = up[k][v]
        return up[0][u]

    def palindromePath(self, n: int, edges: list[list[int]], s: str, queries: list[str]) -> list[bool]:
        self.n = n
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)
        # DFS order from root 0: a subtree is one block
        parent = [-1] * n
        self.depth = [0] * n
        order = []
        stack = [0]
        while stack:
            v = stack.pop()
            order.append(v)
            for w in adj[v]:
                if w == parent[v]:
                    continue
                parent[w] = v
                self.depth[w] = self.depth[v] + 1
                stack.append(w)
        # start[v]: v's place in the order
        self.start = [0] * n
        self.size = [1] * n
        for i in range(n):
            self.start[order[i]] = i
        for i in range(n - 1, 0, -1):
            self.size[parent[order[i]]] += self.size[order[i]]
        # binary lifting table for the LCA
        self.up = [[0] * n for _ in range(17)]
        for v in range(1, n):
            self.up[0][v] = parent[v]
        for k in range(1, 17):
            for v in range(n):
                self.up[k][v] = self.up[k - 1][self.up[k - 1][v]]
        # every letter starts as a subtree flip
        self.tag = [0] * (4 * n)
        letter = [0] * n
        for v in range(n):
            letter[v] = 1 << (ord(s[v]) - ord("a"))
            self.flip_subtree(v, letter[v])
        answer = []
        for q in queries:
            parts = q.split()
            if parts[0] == "update":
                u = int(parts[1])
                new_letter = 1 << (ord(parts[2]) - ord("a"))
                # swap the old letter out, the new one in
                self.flip_subtree(u, letter[u] ^ new_letter)
                letter[u] = new_letter
                continue
            u = int(parts[1])
            v = int(parts[2])
            # shared part cancels; add the LCA back
            mask = self.root_mask(u) ^ self.root_mask(v)
            mask ^= letter[self.lca(u, v)]
            # a palindrome has at most one odd letter
            odd_letters = 0
            for b in range(26):
                if (mask >> b) & 1:
                    odd_letters += 1
            answer.append(odd_letters <= 1)
        return answer
