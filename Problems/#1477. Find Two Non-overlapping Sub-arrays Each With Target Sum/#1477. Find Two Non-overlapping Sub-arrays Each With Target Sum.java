class Solution {
    public int minSumOfLengths(int[] arr, int target) {
        int n = arr.length, INF = Integer.MAX_VALUE;
        // best[i] = shortest valid sub-array lying entirely within arr[0..i]
        int[] best = new int[n];
        int left = 0, sum = 0, cur = INF, ans = INF;
        for (int right = 0; right < n; right++) {
            sum += arr[right];
            // All values are positive, so a window sum only grows.
            while (sum > target) sum -= arr[left++];
            if (sum == target) {
                int len = right - left + 1;
                // Pair it with the shortest window finishing before `left`.
                if (left > 0 && best[left - 1] != INF)
                    ans = Math.min(ans, len + best[left - 1]);
                cur = Math.min(cur, len);
            }
            best[right] = cur;  // running minimum over arr[0..right]
        }
        return ans == INF ? -1 : ans;
    }
}
