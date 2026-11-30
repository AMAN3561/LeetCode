class Solution {
public:
    int totalsum;
    int solveUsingRec(vector<int>& stones, int sum, int idx){
        // base case :
        if(idx == stones.size()){
            if(sum < 0){
                return INT_MAX;
            }
            return sum;
        }

        int positive = solveUsingRec(stones, sum + stones[idx], idx+1);
        int negative = solveUsingRec(stones, sum - stones[idx], idx+1);

        return min(positive, negative);
    }
    int solveUsingMEMO(vector<int>& stones, int idx, int sum, vector<vector<int>>& dp){
        // base case :
        if(idx == stones.size()){
            if(sum < 0){
                return INT_MAX;
            }
            return sum;
        }

        if(dp[idx][sum + totalsum] != -1){
            return dp[idx][sum + totalsum];
        }
        int positive = solveUsingMEMO(stones, idx+1, sum + stones[idx], dp);
        int negative = solveUsingMEMO(stones, idx+1, sum - stones[idx], dp);
        int ans = min(positive, negative);
        dp[idx][sum + totalsum] = ans;
        return dp[idx][sum + totalsum];
    }
    int lastStoneWeightII(vector<int>& stones) {
        int sum = 0;
        int idx = 0;
        int n = stones.size();
        totalsum = accumulate(stones.begin(), stones.end(), 0);
        vector<vector<int>> dp(n+1, vector<int>(2*totalsum+1, -1));
        // int ans = solveUsingRec(stones, sum, idx);
        int ans = solveUsingMEMO(stones, idx, sum, dp);
        return ans;
    }
};