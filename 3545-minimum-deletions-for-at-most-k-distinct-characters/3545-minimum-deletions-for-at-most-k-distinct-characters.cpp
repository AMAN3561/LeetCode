class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> mp;
        int ans = 0;
        for(int i = 0; i<s.length(); i++){
            mp[s[i]]++;
        }
        while(mp.size() > k){
            char chosenChar = '\0';
            int minfreq = INT_MAX;

            for(auto& [ch, freq]: mp){
                if(freq < minfreq){
                    minfreq = freq;
                    chosenChar = ch;
                }
            }
            ans += minfreq;
            mp.erase(chosenChar);
        }
        return ans;
    }
};