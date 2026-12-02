class Solution {
public:
    int solveUsingRec(int& m, int& n, int i, int j){
        if(i == m-1 && j == n-1){
            return 1;
        }
        if(i < 0 || i >= m || j < 0 || j >= n){
            return 0;
        }

        int right = solveUsingRec(m, n, i, j+1);
        int down = solveUsingRec(m, n, i+1, j);

        return right + down;
    }
    int solveUsingMEMO(int& m, int& n, int i, int j, vector<vector<int>>& dp){
        if(i == m-1 && j == n-1){
            return 1;
        }
        if(i < 0 || i >= m || j < 0 || j >= n){
            return 0;
        }
        if(dp[i][j] != -1){
            return dp[i][j];
        }

        int right = solveUsingMEMO(m, n, i, j+1, dp);
        int down = solveUsingMEMO(m, n, i+1, j, dp);
        int ans = right + down;
        dp[i][j] = ans;
        return dp[i][j];
    }
    int solveUsingTABULATION(int& m, int& n){
        vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
        dp[m-1][n-1] = 1;
        for(int i = m-1; i>=0; i--){
            for(int j = n-1; j>=0; j--){
                // Preserve the base case.
                if (i == m - 1 && j == n - 1) {
                    continue;
                }
                int right = dp[i][j+1];
                int down = dp[i+1][j];
                int ans = right + down;
                dp[i][j] = ans;
            }
        }
        return dp[0][0];
    }
    int uniquePaths(int m, int n) {
        int i = 0;
        int j = 0;
        // vector<vector<int>> dp(m+1, vector<int>(n+1, -1));
        // int ans = solveUsingRec(m, n, i, j);
        // int ans = solveUsingMEMO(m, n, i, j, dp);
        int ans = solveUsingTABULATION(m, n);
        return ans;
    }
};