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
    TreeNode* lca(TreeNode* curr, int p, int q) {
        if (curr == nullptr || curr->val == p || curr->val == q) {
            return curr;
        }

        TreeNode* left = lca(curr->left, p, q);
        TreeNode* right = lca(curr->right, p, q);

        if (left && right) {
            return curr;
        }

        return left != nullptr ? left : right;
    }

    int dfs(TreeNode* curr, int target) {
        if (curr == nullptr) {
            return -1;
        }

        if (curr->val == target) {
            return 0;
        }

        int left = dfs(curr->left, target);
        if (left != -1) {
            return left + 1;
        } 

        int right = dfs(curr->right, target);
        return right != -1 ? right + 1 : -1;
    }

public:
    int findDistance(TreeNode* root, int p, int q) {
        root = lca(root, p, q);

        return dfs(root, p) + dfs(root, q);
    }
};