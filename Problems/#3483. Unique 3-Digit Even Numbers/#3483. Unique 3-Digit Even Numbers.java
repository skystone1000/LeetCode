// ============================================================
// 3483. Unique 3-Digit Even Numbers
// Difficulty : Easy
// Tags       : Array, Hash Table, Recursion, Enumeration
// URL        : https://leetcode.com/problems/unique-3-digit-even-numbers/
// ============================================================
class Solution {
    public int totalNumbers(int[] digits) {
        // Only ten digit values exist, so the input collapses to ten counts.
        int[] cnt = new int[10];
        for (int d : digits) cnt[d]++;

        int ans = 0;
        // Hundreds: starts at 1, so a leading zero is impossible by construction.
        for (int a = 1; a <= 9; a++) {
            if (cnt[a] == 0) continue;
            cnt[a]--;                             // claim this copy
            for (int b = 0; b <= 9; b++) {        // tens: any digit still free
                if (cnt[b] == 0) continue;
                cnt[b]--;
                // Units: steps by 2, so every number reached here is even.
                for (int c = 0; c <= 8; c += 2)
                    if (cnt[c] > 0) ans++;
                cnt[b]++;                         // put it back
            }
            cnt[a]++;
        }
        // Every (a, b, c) the loops reach is a different number, so no set.
        return ans;
    }
}
