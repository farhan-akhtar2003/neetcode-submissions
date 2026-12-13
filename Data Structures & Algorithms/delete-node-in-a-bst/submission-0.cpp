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
    TreeNode* findInorderSuccessor(TreeNode* ptr) {
        // no need to check whole right subtree , smallest node will exist at
        // the farthest left . Leftmost node in right subtree = inorder
        // successor.
        // Note: although its farthets left that doesnt make it leaf
        // node it can have right childs.
        while (ptr != NULL && ptr->left != NULL) {
            ptr = ptr->left;  // iterate to the farthets left
        }
        return ptr;
    }

    void deleteHelper(TreeNode*& root) {
        TreeNode* ptr = root;

        // case 1 : if a node is leaf node
        if (ptr->left == NULL && ptr->right == NULL) {
            delete ptr;
            root = NULL;
            return;  // else still after case 1 -> case 2 -> case 3 will follow
        }

        // case 2: if the node has STRICTLY only 1 child ==> assign that current node to
        // its child dont swap in between bcz its BST violation and checks and
        // recursion will behave abnormal
        if (ptr->left != NULL && ptr->right == NULL) {
            root = ptr->left;
            delete ptr;
            return;
        } else if (ptr->right != NULL &&
                   ptr->left == NULL) {  // MUST CHECK BOTH ELSE CASES OF DOUBLE WILL BE VALID HERE
                                         // TOO WITH JUST 1 CHECK
            root = ptr->right;
            delete ptr;
            return;
        }

        // case 3: if the node has 2 child , 2 ways
        //  Inorder Successor: Replace target node with smallest node in right
        //  subtree.
        // Inorder Predecessor: Replace target node with largest node
        //  in left subtree.
        TreeNode* smallestInorderSuccessor = findInorderSuccessor(ptr->right);
        ptr->val = smallestInorderSuccessor->val;
        root->right = deleteNode(
            root->right,
            smallestInorderSuccessor->val);  // here we didnt swapped but assigned value to key and
                                             // the right subtree is still following BST .
        // Whenever recursive function can change the root pointer of a subtree and returns that
        // updated pointer.
    }

    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == NULL) return NULL;

        if (key < root->val)
            root->left = deleteNode(
                root->left,
                key);  // Whenever recursive function can change the root pointer of a subtree and
                       // returns that updated pointer. here during deletion tree have been modified
                       // so we assigned the returned stack address of node to the source root so
                       // that tree is correctly updated
        else if (key > root->val)
            root->right = deleteNode(root->right, key);
        else
            deleteHelper(root);  // aka equal scenario

        return root;
    }
};