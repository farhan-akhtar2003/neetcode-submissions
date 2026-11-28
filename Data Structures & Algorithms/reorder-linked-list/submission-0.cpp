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
    // Store nodes in a stack to access them from the end and insert them
    // alternately between nodes to form L0 -> Ln -> L1 -> Ln-1 -> ... ; finally
    // set the last node's next to nullptr to terminate the list and avoid
    // cycles e.g., 1->4->2->3->4... or unwanted connections.
    void reorderList(ListNode* head) {
        stack<ListNode*> st;

        ListNode* curr = head;
        while (curr != NULL) {
            st.push(curr);
            curr = curr->next;
        }

        int n = st.size();
        n /= 2;  // only pick half of nodes from last for reversal
        curr = head;

        while (n--) {
            ListNode* stTop = st.top();
            st.pop();

            ListNode* temp = curr->next;
            curr->next = stTop;
            stTop->next = temp;

            curr = temp;
        }

        curr->next = nullptr;  // break the last element cycle
    }
};