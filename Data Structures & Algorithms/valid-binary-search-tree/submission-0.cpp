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
    vector<int> arr;

    void inorder(TreeNode* root) {
        if (root == NULL) return;

        inorder(root->left);
        arr.push_back(root->val);
        inorder(root->right);

        return;
    }
    bool isValidBST(TreeNode* root) {
        inorder(root);

        return is_sorted(arr.begin(), arr.end()) &&
               adjacent_find(arr.begin(), arr.end()) ==
                   arr.end();  // inorder -> ascending sorted and adjacent find meaning no
                               // duplicates consecutive elements.
    }
};