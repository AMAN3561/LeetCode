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
    int solveUsingTABULATION(string& s){
        vector<int> dp(s.length()+1, 0);
        dp[s.length()] = 1;
        for(int i = s.length()-1; i>=0; i--){
            if(s[i] == '0') {
                dp[i] = 0;
                continue;
            }
            int ways =  dp[i+1];

            // taking s[idx] & s[idx+1]:
            if(i+1 < s.length()){
                int n = (s[i] - '0') * 10 + (s[i+1] - '0');
                if(n >= 10 && n <= 26){
                    ways += dp[i+2];
                }
            }
            dp[i] = ways;
        }
        return dp[0];
    }
    int solveUsingTABULATIONSO(string& s){
        int curr = 0; // dp[i]
        int next1 = 1;  // dp[i+1]
        int next2 = 0;  // dp[i+2]
        for(int i = s.length()-1; i>=0; i--){
            int ways =  next1;

            // taking s[idx] & s[idx+1]:
            if(i+1 < s.length()){
                int n = (s[i] - '0') * 10 + (s[i+1] - '0');
                if(n >= 10 && n <= 26){
                    ways += next2;
                }
            }
            curr = s[i] == '0' ? 0 : ways;

            // shifting:
            next2 = next1; 
            next1 = curr;
        }
        return next1;
    }
    int numDecodings(string s) {
        int idx = 0;
        // vector<int> dp(s.length(), -1);
        // int ans = solveUsingRec(s, idx);
        // int ans = solveUsingMEMO(s, idx, dp);
        // int ans = solveUsingTABULATION(s);
        int ans = solveUsingTABULATIONSO(s);
        return ans;
    }
};