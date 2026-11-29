/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
   public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int sz = 0;
        ListNode* ptr = head;
        while (ptr != nullptr) {
            sz++;
            ptr = ptr->next;
        }
        ptr = head;

        if (sz == n) {
            head = ptr->next;
            delete ptr;
        } else {
            for (int i = 1; i <= sz && ptr != nullptr && ptr->next != nullptr; i++) {
                if (i == sz - n) {
                    ListNode* temp = ptr->next;
                    ptr->next = temp->next;
                    delete temp;
                }
                ptr = ptr->next;
            }
        }
        return head;
    }
};
