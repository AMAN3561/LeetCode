class Solution {
public:
    int row;
    int col;
    int solveUsingRec(vector<vector<int>>& obstacleGrid, int i, int j) {
        if (i < 0 || i >= row || j < 0 || j >= col || obstacleGrid[i][j] == 1) {
            return 0;
        }
        if (i == row - 1 && j == col - 1) {
            return 1;
        }
        if (i < 0 || i >= row || j < 0 ||
            j >= col) {
            return 0;
        }
        int right = solveUsingRec(obstacleGrid, i, j + 1);
        int down = solveUsingRec(obstacleGrid, i + 1, j);

        return right + down;
    }
    int solveUsingMEMO(vector<vector<int>>& obstacleGrid, int i, int j, vector<vector<int>>& dp) {
        if (i < 0 || i >= row || j < 0 || j >= col || obstacleGrid[i][j] == 1) {
            return 0;
        }
        if (i == row - 1 && j == col - 1) {
            return 1;
        }
        if (i < 0 || i >= row || j < 0 ||
            j >= col) {
            return 0;
        }
        if(dp[i][j] != -1){
            return dp[i][j];
        }
        int right = solveUsingMEMO(obstacleGrid, i, j + 1, dp);
        int down = solveUsingMEMO(obstacleGrid, i + 1, j, dp);
        int ans = right + down;
        dp[i][j] = ans;
        return dp[i][j];
    }
    int solveUsingTABULATION(vector<vector<int>>& obstacleGrid){
        vector<vector<int>> dp(row+1, vector<int>(col+1, 0));
        dp[row-1][col-1] = 1;
        for(int i = row-1; i>=0; i--){
            for(int j = col-1; j>=0; j--){
                // 1. No valid path can pass through an obstacle.
                if (obstacleGrid[i][j] == 1) {
                    dp[i][j] = 0;
                    continue;
                }
                // Preserve the base case.
                if (i == row - 1 && j == col - 1) {
                    continue;
                }
                long long right = dp[i][j+1];
                long long down = dp[i+1][j];
                // Keep intermediate counts within the int range.
                dp[i][j] = static_cast<int>(
                    min(right + down, static_cast<long long>(INT_MAX))
                );
            }
        }
        return dp[0][0];
    }
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        row = obstacleGrid.size();
        col = obstacleGrid[0].size();
        int i = 0;
        int j = 0;
        vector<vector<int>> dp(row+1, vector<int>(col+1, -1));
        // int ans = solveUsingRec(obstacleGrid, i, j);
        // int ans = solveUsingMEMO(obstacleGrid, i, j, dp);
        int ans = solveUsingTABULATION(obstacleGrid);
        return ans;
    }
};