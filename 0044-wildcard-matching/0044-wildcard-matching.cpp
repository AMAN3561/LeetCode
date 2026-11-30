class Solution {
public:
    bool solveUsingRec(string& s, int si, string& p, int pi){
        if(si == s.length() && pi == p.length()){
            return true;
        }
        if(si == s.length() && pi < p.length()){
            while(pi < p.length()){
                if(p[pi++] != '*'){
                    return false;
                }
                return true;
            }
        }

        // single char matching: 
        if(s[si] == p[pi] || p[pi] == '?'){
            return solveUsingRec(s, si+1, p, pi+1);
        }
        if(p[pi] == '*'){
            // treats * as empty:
            auto caseA = solveUsingRec(s, si+1, p, pi+1);

            // let * consume 1 char of s:
            auto caseB = solveUsingRec(s, si+1, p, pi);

            return caseA || caseB;
        }
        return false;
    }
    bool solveUsingMEMO(string& s, int si, string& p, int pi, vector<vector<int>>& dp){
        if(si == s.length() && pi == p.length()){
            return true;
        }
        if(pi == p.length()){
            return false;
        }
        if(si == s.length() && pi < p.length()){
            while(pi < p.length()){
                if(p[pi] != '*'){
                    return false;
                }
                pi++;
            }
            return true;
        }
        if(dp[si][pi] != -1){
            return dp[si][pi];
        }
        int ans = false;
        // single char matching: 
        if(s[si] == p[pi] || p[pi] == '?'){
            ans = solveUsingMEMO(s, si+1, p, pi+1, dp);
        }
        else if(p[pi] == '*'){
            // treats * as empty:
            auto caseA = solveUsingMEMO(s, si, p, pi+1, dp);

            // let * consume 1 char of s:
            auto caseB = solveUsingMEMO(s, si+1, p, pi, dp);

            ans = caseA || caseB;
        }
        dp[si][pi] = ans;
        return dp[si][pi];
    }
    bool solveUsingTABULATION(string& s, string& p){
        vector<vector<bool>> dp(s.length()+1, vector<bool>(p.length()+1, 0));

        dp[s.size()][p.size()] = true;

        for(int pi = p.length()-1; pi>=0; pi--){
            dp[s.length()][pi] = p[pi] == '*' && dp[s.length()][pi+1];
        }

        for(int si = s.length()-1; si>=0; si--){
            for(int pi = p.length()-1; pi>=0; pi--){
                int ans = false;
                // single char matching: 
                if(s[si] == p[pi] || p[pi] == '?'){
                    ans = dp[si+1][pi+1];
                }
                else if(p[pi] == '*'){
                    // treats * as empty:
                    auto caseA = dp[si][pi+1];

                    // let * consume 1 char of s:
                    auto caseB = dp[si+1][pi];

                    ans = caseA || caseB;
                }
                dp[si][pi] = ans;
            }
        }
        return dp[0][0];
    }
    bool isMatch(string s, string p) {
        int si = 0;
        int pi = 0;
        vector<vector<int>> dp(s.length()+1, vector<int>(p.length()+1, -1));
        // bool ans = solveUsingRec(s, si, p, pi);
        // bool ans = solveUsingMEMO(s, si, p, pi, dp);
        bool ans = solveUsingTABULATION(s, p);
        return ans;
    }
};