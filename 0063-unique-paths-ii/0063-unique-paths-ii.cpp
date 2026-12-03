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
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        row = obstacleGrid.size();
        col = obstacleGrid[0].size();
        int i = 0;
        int j = 0;
        vector<vector<int>> dp(row+1, vector<int>(col+1, -1));
        // int ans = solveUsingRec(obstacleGrid, i, j);
        int ans = solveUsingMEMO(obstacleGrid, i, j, dp);
        return ans;
    }
};