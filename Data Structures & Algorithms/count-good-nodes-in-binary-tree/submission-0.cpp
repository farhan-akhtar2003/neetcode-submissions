/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
   public:
    // TC: O(N)
    // SC: O(H) stack size
    // Top-down path state must be passed down recursion, not stored in shared global variable.

    // int MAXM_NODE = INT_MIN; // wrong dont use global max as it will be shared in every recursive
    // call, pass maxm in every call bcz we need max only in its ancestor Current node >= maximum
    // value among its ancestors from (root → current node).

    int cntGoodNodes(TreeNode* root, int maxmNode) {
        if (root == NULL) return 0;

        maxmNode = max(maxmNode,
                       root->val);  // during top -> bottom have maxm node calculated every ancestor

        int leftSideCnt = cntGoodNodes(root->left, maxmNode);
        int rightSideCnt = cntGoodNodes(root->right, maxmNode);

        return (root->val >= maxmNode ? 1 : 0) + leftSideCnt + rightSideCnt;
    }

    int goodNodes(TreeNode* root) { return cntGoodNodes(root, INT_MIN); }
};