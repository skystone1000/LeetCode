class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        const int n = arr.size(), INF = 1e9;
        // best[i] = shortest valid sub-array lying entirely within arr[0..i]
        vector<int> best(n, INF);
        int left = 0, sum = 0, cur = INF, ans = INF;
        for (int right = 0; right < n; ++right) {
            sum += arr[right];
            // All values are positive, so a window sum only grows: one
            // sliding window sees every candidate.
            while (sum > target) sum -= arr[left++];
            if (sum == target) {
                const int len = right - left + 1;
                // Pair it with the shortest window finishing before `left`.
                if (left > 0 && best[left - 1] < INF)
                    ans = min(ans, len + best[left - 1]);
                cur = min(cur, len);
            }
            best[right] = cur;  // running minimum over arr[0..right]
        }
        return ans == INF ? -1 : ans;
    }
};
