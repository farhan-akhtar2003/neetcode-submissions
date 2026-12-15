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
    priority_queue<int, vector<int>, greater<int>> pq;

    void dfs(TreeNode* root) {
        if (root == NULL) return;

        dfs(root->left);
        dfs(root->right);

        pq.push(root->val);

        return;
    }

    int kthSmallest(TreeNode* root, int k) {
        dfs(root);

        while (k > 1) {
            pq.pop();
            k--;
        }

        return pq.top();
    }
};