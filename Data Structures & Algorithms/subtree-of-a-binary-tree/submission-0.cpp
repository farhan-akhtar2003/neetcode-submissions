/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. isSameTree() checks whether two trees are identical.
    2. isSubtree() traverses main tree to find matching root values.
    3. If values match, call isSameTree(). If identical, return true.
    4. Otherwise continue searching left and right subtrees.
    5. If either side returns true, subtree exists.
    TC: O(n*m) n, m is the no of nodes in both tree
    SC: O(n+m) basically no of nodes are asserted in the stack while going down in recursive check
    ====================================END OF APPROACH=====================================
    */
    bool isSameTree(TreeNode* root, TreeNode* subRoot) {
        if (root == NULL && subRoot == NULL) return true;  // means past leaf node too
        if (root == NULL || subRoot == NULL) return false;
        if (root->val != subRoot->val) return false;
        return isSameTree(root->left, subRoot->left) && isSameTree(root->right, subRoot->right);
    }

    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if (subRoot == NULL) return true;
        if (root == NULL) return false;

        // if at a time nodes val with subroot is same check if their childs form sub trees
        if (root->val == subRoot->val)
            if (isSameTree(root, subRoot)) return true;

        // but it may happens that 1st time it failed returned false and same subroot node value
        // comes again so check child of main root tree and exact subroot node.
        return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
    }
};