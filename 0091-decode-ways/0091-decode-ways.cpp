class Solution {
public:
    int solveUsingRec(string& s, int idx){
        // base case: 
        if(idx == s.length()) return 1;

        if(s[idx] == '0') return 0;

        int ways =  solveUsingRec(s, idx+1);

        // taking s[idx] & s[idx+1]:
        if(idx+1 < s.length()){
            int n = (s[idx] - '0') * 10 + (s[idx+1] - '0');
            if(n >= 10 && n <= 26){
                ways += solveUsingRec(s, idx+2);
            }
        }
        return ways;
    }
    int solveUsingMEMO(string& s, int idx, vector<int>& dp){
        // base case: 
        if(idx == s.length()) return 1;
        if(s[idx] == '0') return 0;
        if(dp[idx] != -1){
            return dp[idx];
        }

        int ways =  solveUsingMEMO(s, idx+1, dp);

        // taking s[idx] & s[idx+1]:
        if(idx+1 < s.length()){
            int n = (s[idx] - '0') * 10 + (s[idx+1] - '0');
            if(n >= 10 && n <= 26){
                ways += solveUsingMEMO(s, idx+2, dp);
            }
        }
        dp[idx] = ways;
        return dp[idx];
    }
    int numDecodings(string s) {
        int idx = 0;
        vector<int> dp(s.length(), -1);
        // int ans = solveUsingRec(s, idx);
        int ans = solveUsingMEMO(s, idx, dp);
        return ans;
    }
};