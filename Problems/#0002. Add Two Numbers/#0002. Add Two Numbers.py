# ================================================================================================
# 2. Add Two Numbers
# Difficulty: Medium
# Tags: Linked List, Math, Recursion
# URL: https://leetcode.com/problems/add-two-numbers/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE
# of them into LeetCode.
# ================================================================================================

# ------------------------------------------------------------------------------------------------
# Approach 1 of 2: Copy the Digits Into Arrays
# Time: O(n + m) Space: O(n + m)
# ------------------------------------------------------------------------------------------------
class Solution:
    def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        # copy each list's digits into an array
        a = []
        b = []
        while l1 is not None:
            a.append(l1.val)
            l1 = l1.next
        while l2 is not None:
            b.append(l2.val)
            l2 = l2.next
        # add the arrays place by place, ones first
        digits = []
        carry = 0
        for i in range(max(len(a), len(b))):
            total = carry
            if i < len(a):
                total += a[i]
            if i < len(b):
                total += b[i]
            digits.append(total % 10)
            carry = total // 10
        if carry > 0:
            digits.append(carry)
        # build the answer list from the digits
        dummy = ListNode(0)
        tail = dummy
        for d in digits:
            tail.next = ListNode(d)
            tail = tail.next
        return dummy.next

# ------------------------------------------------------------------------------------------------
# Approach 2 of 2: One Pass With a Carry (optimal)
# Time: O(max(n, m)) Space: O(1)
# ------------------------------------------------------------------------------------------------
class Solution:
    def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        # a dummy node to hang the answer on
        dummy = ListNode(0)
        tail = dummy
        carry = 0
        # go on while a digit or a carry is left
        while l1 is not None or l2 is not None or carry > 0:
            total = carry
            if l1 is not None:
                total += l1.val
                l1 = l1.next
            if l2 is not None:
                total += l2.val
                l2 = l2.next
            # write the last digit, carry the rest
            tail.next = ListNode(total % 10)
            tail = tail.next
            carry = total // 10
        return dummy.next
