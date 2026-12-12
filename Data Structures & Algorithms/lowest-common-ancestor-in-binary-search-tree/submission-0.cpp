/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Go from root towards both nodes p and q.
    2. Use BST property:
       - Both values smaller than root->val → move to LEFT sub tree.
       - Both values greater than root->val → move to RIGHT sub tree.
    3. First divergent node is LCA aka where upper 2 case is not valid one lies in left and another
    in right.
       - One value equals current node → current node is LCA.
       - One value smaller left and other greater right → current node is LCA.
    4. No need to use binary lifting; BST sorted trees ease the separation
    ======================================END OF APPROACH=====================================
    */

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == NULL) return NULL;

        int valP = p->val;
        int valQ = q->val;

        if (valP < root->val && valQ < root->val)
            return lowestCommonAncestor(root->left, p,
                                        q);  // Both targets smaller -> LCA must be in left side.
        else if (valP > root->val && valQ > root->val)
            return lowestCommonAncestor(root->right, p,
                                        q);  // Both targets larger -> LCA must be in right side.
        else
            return root;  // here reached it means either both node become equal or splitted one to
                          // right && another to left
    }
};