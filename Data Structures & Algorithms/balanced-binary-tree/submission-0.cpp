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
    // APPROACH 1: TC: O(n2) SC: O(n2) for approach 1 bcz we are caluclating height pf each node
    // again and again even if we have already did it last time
    int depth1(TreeNode* root) {
        if (root == NULL) return 0;

        int left = depth(root->left);
        int right = depth(root->right);

        return max(left, right) + 1;  // assigning (0,0) + 1 level per depth from bottom tree
    }

    /*
    =========================================APPROACH 2=======================================
    1. Use Postorder DFS (Left → Right → Root).
    2. Calculate left and right subtree heights recursively.
    3. If either subtree returns -1, propagate -1 (already unbalanced).
    4. If height difference > 1, return -1.
    5. Otherwise return max(left, right) + 1.
    6. Final answer: depth(root) != -1.
    TC: O(n)
    ====================================END OF APPROACH 2=====================================
    */
    int depth(TreeNode* root) {
        if (root == NULL) return 0;

        int left = depth(root->left);
        if (left == -1)
            return -1;  // to avoid further calls and recursion and optimize tc immediately return
                        // -1

        int right = depth(root->right);
        if (right == -1) return -1;

        if (abs(left - right) > 1)
            return -1;  // check this current node balancing and unbalanced return -1

        return max(left, right) + 1;  // return height to ist parent
    }

    bool isBalanced(TreeNode* root) {
        return depth(root) != -1 ? true : false;

        // if(!root) return true;

        // // check child of the CURRENT PARENT node
        // int depthOfLeftChild = depth(root->left);
        // int depthOfRightChild = depth(root->right);

        // if(abs(depthOfLeftChild - depthOfRightChild) > 1) return false; // check at that level
        // aka child, grandchild etc if its balance or not if a single one fails at any level return
        // false.

        // return isBalanced(root->left) && isBalanced(root->right); // now move to the grandchilds
        // and so on aka PARENT will be changed .
    }
};