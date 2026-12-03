/*
You are given two non - empty linked lists representing two non -
    negative integers.The digits are stored in reverse order,
    and each of their nodes contains a single
            digit.Add the two numbers and return the sum as a linked list.

        You may assume the two numbers do not contain any leading zero,
    except the number 0 itself.

    Example 1 :

    Input : l1 = [ 2, 4, 3 ],
            l2 = [ 5, 6, 4 ] Output : [ 7, 0, 8 ] Explanation : 342 + 465 = 807.

            Example 2 :

    Input : l1 = [0],
            l2 = [0] Output : [0]

                              Example 3 :

    Input : l1 = [ 9, 9, 9, 9, 9, 9, 9 ],
            l2 = [ 9, 9, 9, 9 ] Output : [ 8, 9, 9, 9, 0, 0, 0, 1 ]
            '''
*/
#include <iostream>

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {};

    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution {
   public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int first_number;
        int second_number;
        ListNode* current = l1;
        while (current != nullptr) {
            std::cout << current->val << " ";

            current = current->next;
        }
        return nullptr;
    }
};

int main() {
    ListNode* l1 = new ListNode(2, new ListNode(3, new ListNode(4)));

    ListNode* l2 = new ListNode(4, new ListNode(5, new ListNode(6)));

    Solution sol;

    ListNode* result = sol.addTwoNumbers(l1, l2);
    return 0;
}
