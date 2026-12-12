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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (root == NULL)
            return new TreeNode(val);  // cases where iterating traversal the left or right is null
                                       // means that place is the new ndoe not both together like
                                       // 5,null,10 so insert 4 will be at left of 5 which is null

        if (root->val < val)  // will insert to the right sub tree
            insertIntoBST(root->right, val);
        else if (root->val > val)  // will insert to the left sub tree
            insertIntoBST(root->left, val);

        // INSERTION PHASE , not necessary that parent will have no child it can have one null and
        // other child too
        if (root->left == NULL && root->val > val) {
            TreeNode* newNode = new TreeNode(val);
            root->left = newNode;
        }
        if (root->right == NULL && root->val < val) {
            TreeNode* newNode = new TreeNode(val);
            root->right = newNode;
        }

        return root;
    }
};