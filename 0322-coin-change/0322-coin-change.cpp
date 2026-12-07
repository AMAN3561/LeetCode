class Solution {
public:
    const int INF = 1e9;
    int solve(vector<int>& coins, int amount, int index){
        // base case :
        if(amount == 0){
            return 0;
        }
        if(amount < 0){
            return -1;
        }
        if(index >= coins.size()){
            return -1;
        }
        // 1. case mai solve karunga baaki recursion sambhal lega:
        int includeAns = INT_MAX;
        if(coins[index] <= amount){
            int ans = solve(coins, amount - coins[index], index);

            if(ans != -1){
                includeAns = 1 + ans;
            }
        }
        int excludeans = solve(coins, amount, index+1);
        if(includeAns == INT_MAX && excludeans == -1){
            return -1;
        }
        if(includeAns == INT_MAX){
            return excludeans;
        }
        if(excludeans == -1){
            return includeAns;
        }
        int minimum_coins = min(includeAns, excludeans);
        return minimum_coins;
    }
    int solveUsingMEMO(vector<int>& coins, int amount, int index, vector<vector<int>>& dp){
        // base case :
        if(amount == 0){
            return 0;
        }
        if(amount < 0){
            return INF;
        }
        if(index >= coins.size()){
            return INF;
        }
        if(dp[amount][index] != -1){
            return dp[amount][index];
        }
        // 1. case mai solve karunga baaki recursion sambhal lega:
        int includeAns = INF;
        if(coins[index] <= amount){
            int ans = solveUsingMEMO(coins, amount - coins[index], index, dp);

            if(ans != INF){
                includeAns = 1 + ans;
            }
        }
        int excludeans = solveUsingMEMO(coins, amount, index+1, dp);
        
        int minimum_coins = min(includeAns, excludeans);
        dp[amount][index] = minimum_coins;
        return dp[amount][index];
    }
    int coinChange(vector<int>& coins, int amount) {
        int index = 0;
        // int ans = solve(coins, amount, index);
        vector<vector<int>> dp(amount+1, vector<int>(coins.size()+1, -1));
        int ans = solveUsingMEMO(coins, amount, index, dp);
        return ans == INF ? -1 : ans;
    }
};