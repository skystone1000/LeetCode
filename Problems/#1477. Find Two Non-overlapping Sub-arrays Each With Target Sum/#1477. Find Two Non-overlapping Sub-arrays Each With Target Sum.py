class Solution:
    def minSumOfLengths(self, arr: List[int], target: int) -> int:
        n = len(arr)
        INF = float("inf")
        # best[i] = shortest valid sub-array lying entirely within arr[0..i]
        best = [INF] * n
        left = total = 0
        cur = ans = INF
        for right, value in enumerate(arr):
            total += value
            # All values are positive, so a window sum only grows: one
            # sliding window sees every candidate, at most one per left edge.
            while total > target:
                total -= arr[left]
                left += 1
            if total == target:
                length = right - left + 1
                # Pair it with the shortest window finishing before `left`.
                if left > 0 and best[left - 1] < INF:
                    ans = min(ans, length + best[left - 1])
                cur = min(cur, length)
            best[right] = cur  # running minimum over arr[0..right]
        return -1 if ans == INF else ans
