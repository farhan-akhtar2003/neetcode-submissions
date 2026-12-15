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
    TreeNode* removeLeafNodes(TreeNode* root, int target) {
        if (root == NULL) return NULL;

        root->left = removeLeafNodes(root->left, target);
        root->right = removeLeafNodes(root->right, target);

        if (root->val == target && root->left == NULL && root->right == NULL) {
            // TreeNode* ptr = root;
            // delete ptr;   // DELETE IS FINE BUT IF SOURCE ROOT NODE BECOMES EMPTY IT MAKES
            // DANGLING POINTER root = NULL; // Returning NULL disconnects node while delete frees
            // memory. These are two different operations.
            return NULL;  // SO JUST RETURN NULL AKA FREE THAT NODE NOP CONNECTION
        }

        return root;
    }
};