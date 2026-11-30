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
    vector<double> averageOfLevels(TreeNode* root) {
        // base case
        if (root == nullptr) {
            return {};
        }
        // how to know nodes are at the same level, stop counting when reach the value of the rightmost node 
        
        int size = 0;
        int last_node = 0;  

        queue<TreeNode*> q;
        vector<double> lev_avg; 
        q.push(root);
        last_node = root->val;
        // empty queue
        while (q.empty() == false) {
            // retrieve and 
            int level_size = q.size();
            double level_val = 0.0;
            for (int i = 0; i < level_size; i++) {
                TreeNode* curr_node = q.front();
                q.pop();

                if (curr_node->left != nullptr) {
                    q.push(curr_node->left);
                }
                if (curr_node->right != nullptr) {
                    q.push(curr_node->right);
                }
                level_val += static_cast<double>(curr_node->val);
            }
            lev_avg.push_back(static_cast<double>(level_val / level_size));
        }
        return lev_avg;
    }
};