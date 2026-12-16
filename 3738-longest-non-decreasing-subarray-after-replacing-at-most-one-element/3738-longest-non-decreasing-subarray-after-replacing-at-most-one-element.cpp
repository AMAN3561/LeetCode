class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int i = 0;
        int prevSubarrayLen = 0;
        int result = 1;
        while (i < n) {
            int j = i;
            while (j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }
            int len = j - i + 1;
            // case 1: increasing by +1
            result = max(result, min(n, len + 1));
            // case 2: explore merging:
            if (i >= 2) {
                bool changeLelft = (nums[i - 2] <= nums[i]);
                bool changeCurr = (i + 1 < n) && (nums[i - 1] <= nums[i + 1]);
                if (changeLelft || changeCurr) {
                    result = max(result, prevSubarrayLen + len);
                }
            }
            prevSubarrayLen = len;
            i = j + 1;
        }
        return result;
    }
};