class Solution {
public:
    int solve(TreeNode* &root){
        int sum = 0;
        if(root == nullptr){
            return 0;
        }
        if(root->left && root->left->left == nullptr && root->left->right == nullptr){
            sum += root->left->val;
        }
        else{
            sum += solve(root->left);
        }
        sum += solve(root->right);
        return sum;
    }
    int sumOfLeftLeaves(TreeNode* root) {
        int ans = solve(root);
        return ans;
    }
};