class Solution {
public:
    int solveUsingRec(vector<int>& days, vector<int>& costs, int n, int i){
        if(i >= n){
            return 0;
        }
        // 1 day pass: 
        int cost_1 = costs[0] + solveUsingRec(days, costs, n, i+1);

        // 7 day pass: 
        int j = i; 
        int max_day = days[i] + 7;
        while(j<n && days[j] < max_day){
            j++;
        }
        int cost_7 = costs[1] + solveUsingRec(days, costs, n, j);

        j = i;
        max_day = days[i] + 30;

        while(j<n && days[j] < max_day){
            j++;
        }

        int cost_30 = costs[2] + solveUsingRec(days, costs, n, j);

        return min({cost_1, cost_7, cost_30});
    }
    int solveUsingMEMO(vector<int>& days, vector<int>& costs, int n, int i, vector<int>& dp){
        if(i >= n){
            return 0;
        }
        if(dp[i] != -1){
            return dp[i];
        }
        // 1 day pass: 
        int cost_1 = costs[0] + solveUsingMEMO(days, costs, n, i+1, dp);

        // 7 day pass: 
        int j = i; 
        int max_day = days[i] + 7;
        while(j<n && days[j] < max_day){
            j++;
        }
        int cost_7 = costs[1] + solveUsingMEMO(days, costs, n, j, dp);

        j = i;
        max_day = days[i] + 30;

        while(j<n && days[j] < max_day){
            j++;
        }

        int cost_30 = costs[2] + solveUsingMEMO(days, costs, n, j, dp);

        return dp[i] = min({cost_1, cost_7, cost_30});
    }
    int solveUsingTABULATION(vector<int>& days, vector<int>& costs, int n){
        vector<int> dp(366, 0);

        for(int I = n-1; I>=0; I--){
            int cost_1 = costs[0] + dp[I+1];
            // 7 day pass: 
            int j = I; 
            int max_day = days[I] + 7;
            while(j<n && days[j] < max_day){
                j++;
            }
            int cost_7 = costs[1] + dp[j];
            j = I;
            max_day = days[I] + 30;
            while(j<n && days[j] < max_day){
                j++;
            }
            int cost_30 = costs[2] + dp[j];
            dp[I] = min({cost_1, cost_7, cost_30});
        }
        return dp[0];
    }
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int n = days.size();
        vector<int> dp(366, -1);
        // int ans = solveUsingRec(days, costs, n, 0);
        // int ans = solveUsingMEMO(days, costs, n, 0, dp);
        int ans = solveUsingTABULATION(days, costs, n);
        return ans;
    }
};