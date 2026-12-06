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
    // Approach 1: Diameter through a node = height of left subtree + height of
    // right subtree. Approach 2: Find the farthest node from the root, then
    // find the farthest node from it. Limitation: This works for an undirected
    // graph but not directly for a binary tree. Here in this tree it only
    // allows movement from parent to child, not child to parent. We would need
    // parent pointers (or convert the tree into an undirected graph) to apply
    // the two DFS/BFS diameter approach.

    int diameter = 0;

    int heightOfSubTree(TreeNode* root) {
        if (root == NULL) return 0;

        int leftSideHeight = heightOfSubTree(root->left);
        int rightSideHeight = heightOfSubTree(root->right);

        diameter = max(diameter, leftSideHeight + rightSideHeight);
        return max(leftSideHeight, rightSideHeight) + 1;  // from bottom +1 ==> 1+(0,0)
    }

    int diameterOfBinaryTree(TreeNode* root) {
        heightOfSubTree(root);
        return diameter;
    }
};