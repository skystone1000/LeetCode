// =============================================================
// 3842. Toggle Light Bulbs
// Difficulty: Easy
// Tags: Array, Hash Table, Sorting, Simulation
// URL: https://leetcode.com/problems/toggle-light-bulbs/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// =============================================================

// -------------------------------------------------------------
// Approach 1 of 3: Count Each Bulb
// Time: O(d · n) Space: O(1)
// -------------------------------------------------------------
class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        List<Integer> result = new ArrayList<>();
        // try every bulb in order
        for (int b = 1; b <= 100; b++) {
            int count = 0;
            for (int x : bulbs) {
                if (x == b) count++;
            }
            // an odd count leaves it on
            if (count % 2 == 1) result.add(b);
        }
        return result;
    }
}

// -------------------------------------------------------------
// Approach 2 of 3: Sort and Count Runs
// Time: O(n log n) Space: O(n)
// -------------------------------------------------------------
class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        // equal numbers end up side by side
        List<Integer> s = new ArrayList<>(bulbs);
        Collections.sort(s);
        List<Integer> result = new ArrayList<>();
        int n = s.size();
        int i = 0;
        while (i < n) {
            // j moves past this run of equal numbers
            int j = i;
            while (j < n && s.get(j).equals(s.get(i))) j++;
            // an odd run leaves the bulb on
            if ((j - i) % 2 == 1) result.add(s.get(i));
            i = j;
        }
        return result;
    }
}

// -------------------------------------------------------------
// Approach 3 of 3: Flip a Switch per Bulb (optimal)
// Time: O(n + d) Space: O(d)
// -------------------------------------------------------------
class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        // on[b] is true while bulb b is lit
        boolean[] on = new boolean[101];
        for (int b : bulbs) {
            on[b] = !on[b];
        }
        // read the lit bulbs in order
        List<Integer> result = new ArrayList<>();
        for (int b = 1; b <= 100; b++) {
            if (on[b]) result.add(b);
        }
        return result;
    }
}
