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
    std::unordered_set<TreeNode*> visited_;
public:
    TreeNode* correctBinaryTree(TreeNode* root) {
        if (!root || visited_.contains(root->right)) {
            return nullptr;
        }

        root->right = correctBinaryTree(root->right);
        visited_.insert(root);
        root->left = correctBinaryTree(root->left);

        return root;
    }
};