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
    int solveUsingTABULATION(vector<int>& stones, int idx, int sum){
        vector<vector<int>> dp(stones.size()+1, vector<int>(2*totalsum+1, 0));

        for(int S = -totalsum; S<=totalsum; S++){
            dp[stones.size()][S+totalsum] = S < 0 ? INT_MAX : S;
        }
        for(int i = stones.size()-1; i>=0; i--){
            for(int j = totalsum; j>= -totalsum; j--){
                int positive = INT_MAX, negative = INT_MAX;
                if(j+stones[i] <= totalsum){
                    positive = dp[i+1][totalsum + j + stones[i]];
                }
                if(j-stones[i] >= -totalsum){
                    negative = dp[i+1][totalsum + j - stones[i]];
                }
                dp[i][j+totalsum] = min(positive, negative);
            }
        }
        return dp[0][totalsum];
    }
    int solveUsingTABULATIONSO(vector<int>& stones, int idx, int sum){
        vector<int> curr(2*totalsum+1, 0);
        vector<int> next(2*totalsum+1, 0);
        for(int S = -totalsum; S<=totalsum; S++){
            next[S+totalsum] = S < 0 ? INT_MAX : S;
        }
        for(int i = stones.size()-1; i>=0; i--){
            for(int j = totalsum; j>= -totalsum; j--){
                int positive = INT_MAX, negative = INT_MAX;
                if(j+stones[i] <= totalsum){
                    positive = next[totalsum + j + stones[i]];
                }
                if(j-stones[i] >= -totalsum){
                    negative = next[totalsum + j - stones[i]];
                }
                curr[j+totalsum] = min(positive, negative);
            }
            next = curr;
        }
        return curr[totalsum];
    }
    int solve_M2Rec(vector<int>& stones, int idx, int sum){
        // the sum is summation of g1 -> g1- group1.
        if(idx == stones.size()){
            int g1sum = sum;
            int g2sum = totalsum - g1sum;
            return abs(g1sum-g2sum);
        }
        // 1 case of Rec: 
        int inc = solve_M2Rec(stones, idx+1, sum+stones[idx]);
        int exc = solve_M2Rec(stones, idx+1, sum);

        return min(inc, exc);
    }
    int solve_M2MEMO(vector<int>& stones, int idx, int sum, vector<vector<int>>& dp){
        // the sum is summation of g1 -> g1- group1.
        if(idx == stones.size()){
            int g1sum = sum;
            int g2sum = totalsum - g1sum;
            return abs(g1sum-g2sum);
        }
        if(dp[idx][sum] != -1){
            return dp[idx][sum];
        }
        // 1 case of Rec: 
        int inc = solve_M2MEMO(stones, idx+1, sum+stones[idx], dp);
        int exc = solve_M2MEMO(stones, idx+1, sum, dp);

        int ans = min(inc, exc);
        dp[idx][sum] = ans;
        return dp[idx][sum];
    }
    int lastStoneWeightII(vector<int>& stones) {
        int sum = 0;
        int idx = 0;
        int n = stones.size();
        totalsum = accumulate(stones.begin(), stones.end(), 0);
        vector<vector<int>> dp(n+1, vector<int>(2*totalsum+1, -1));
        // int ans = solveUsingRec(stones, sum, idx);
        // int ans = solveUsingMEMO(stones, idx, sum, dp);
        // int ans = solveUsingTABULATION(stones, idx, sum);
        // int ans = solveUsingTABULATIONSO(stones, idx, sum);
        // int ans = solve_M2Rec(stones, idx, sum);
        int ans = solve_M2MEMO(stones, idx, sum, dp);
        return ans;
    }
};