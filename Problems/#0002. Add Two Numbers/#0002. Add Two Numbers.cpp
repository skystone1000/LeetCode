// ===========================================================================
// 2. Add Two Numbers
// Difficulty: Medium
// Tags: Linked List, Math, Recursion
// URL: https://leetcode.com/problems/add-two-numbers/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 2: Copy the Digits Into Arrays
// Time: O(n + m) Space: O(n + m)
// ---------------------------------------------------------------------------
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // copy each list's digits into an array
        vector<int> a;
        vector<int> b;
        for (ListNode* p = l1; p != nullptr; p = p->next) a.push_back(p->val);
        for (ListNode* p = l2; p != nullptr; p = p->next) b.push_back(p->val);
        // add the arrays place by place, ones first
        vector<int> digits;
        int carry = 0;
        int n = max(a.size(), b.size());
        for (int i = 0; i < n; i++) {
            int sum = carry;
            if (i < a.size()) sum += a[i];
            if (i < b.size()) sum += b[i];
            digits.push_back(sum % 10);
            carry = sum / 10;
        }
        if (carry > 0) digits.push_back(carry);
        // build the answer list from the digits
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        for (int d : digits) {
            tail->next = new ListNode(d);
            tail = tail->next;
        }
        return dummy->next;
    }
};

// ---------------------------------------------------------------------------
// Approach 2 of 2: One Pass With a Carry (optimal)
// Time: O(max(n, m)) Space: O(1)
// ---------------------------------------------------------------------------
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // a dummy node to hang the answer on
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        int carry = 0;
        // go on while a digit or a carry is left
        while (l1 != nullptr || l2 != nullptr || carry > 0) {
            int sum = carry;
            if (l1 != nullptr) {
                sum += l1->val;
                l1 = l1->next;
            }
            if (l2 != nullptr) {
                sum += l2->val;
                l2 = l2->next;
            }
            // write the last digit, carry the rest
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
            carry = sum / 10;
        }
        return dummy->next;
    }
};

// ---------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------
class Solution {
public:
  ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode* dummy = new ListNode(0);
    ListNode* tail = dummy;
    int carry = 0;
    while (l1 != nullptr || l2 != nullptr || carry > 0) {
      int sum = carry;
      if (l1 != nullptr) sum += l1->val;
      if (l2 != nullptr) sum += l2->val;
      if (l1 != nullptr) l1 = l1->next;
      if (l2 != nullptr) l2 = l2->next;
      // write one digit, carry the rest
      tail->next = new ListNode(sum % 10);
      tail = tail->next;
      carry = sum / 10;
    }
    return dummy->next;
  }
};
