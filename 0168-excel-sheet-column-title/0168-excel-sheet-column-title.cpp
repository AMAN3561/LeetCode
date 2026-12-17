class Solution {
public:
    string convertToTitle(int n) {
        string ans = "";
        while (n > 0) {
            n--;
            int rem = n % 26;
            char ch = 'A' + rem;
            ans += ch;
            n = n / 26;
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};