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
    void bfs(TreeNode* root, vector<vector<int>>& vec) {
        queue<TreeNode*> que;
        que.push(root);

        while (!que.empty()) {  // process all levels of tree until queue is empty.
            int sz = que.size();
            vector<int> perLevel;  // 2 D array per level new array

            for (int i = 0; i < sz; i++) {  // process only the current level's nodes.
                TreeNode* currNode = que.front();
                que.pop();

                perLevel.push_back(currNode->val);

                if (currNode->left != NULL) que.push(currNode->left);
                if (currNode->right != NULL) que.push(currNode->right);
            }

            vec.push_back(perLevel);
        }
    }

    vector<vector<int>> levelOrder(TreeNode* root) {
        if (root == NULL) return {};

        vector<vector<int>> ans;
        bfs(root, ans);
        return ans;
    }
};