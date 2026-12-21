class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        unordered_set<int> seen;
        vector<int>& v = nums;
        for(auto x: v){
            seen.insert(x);
        }
        return nums.size() - seen.size();
    }
};