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
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        stack<ListNode*> st;

        ListNode* dummy = new ListNode(0);
        dummy->next = head;

        ListNode* ptr = head;
        ListNode* prev = dummy;

        ListNode* rightNode = nullptr;
        int i = 1;
        while (ptr != NULL) {
            if (i >= left && i <= right) st.push(ptr);
            if (i == left - 1) prev = ptr;
            if (i == right) rightNode = ptr->next;

            i++;
            ptr = ptr->next;
        }

        // append node by reversing aka poping from stack gives reverse order
        while (!st.empty()) {
            ListNode* node = st.top();
            st.pop();

            prev->next = node;  // NOTE HERE AS U CANT ASSIGNE NEXT TO A NULLPTR
                                // , SO WE USE DUMMY NODE CONCEPT ELSE COMPILE
                                // ISSUES. nullptr->next = node >>> WRONG
            prev = node;
        }

        // append last reversed node to leftout right tail nodes series
        prev->next = rightNode;

        return dummy->next;  // not use head bcz if left == 1 then head will be reversed too
    }
};