class Solution {
public:
    /*
    solve using memoziation
     0,1, 2, 3,4  5
    [2,4,100,2,1] 0
    English Definition:
     n_robs[i] represents the max value we can take nums[i..n]
    if choose to rob a house, money += nums[i] && i + 2
    or
    go to i + 1 nums

    should
    */
    int rob(vector<int>& nums) {
        int n = nums.size();
        vector<int> n_robs(n + 1, -1);
        n_robs[n] = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (i == n - 1) {
                n_robs[i] = nums[i];

            } else {
                n_robs[i] = max(nums[i] + n_robs[i + 2], n_robs[i + 1]);
            }
        }
        return n_robs[0];
    }
};