class Solution {
public:
    int secondHighest(string s) {
        int n = s.length();
        unordered_set<int> st;
        priority_queue<int> pq;

        for(int i = 0; i<n; i++){
            if(isdigit(s[i])){
                st.insert(s[i] - '0');
            }
        }
        if(st.size() < 2){
            return -1;
        }
        for(int x: st){
            pq.push(x);
        }
        
        pq.pop();
        return pq.top();
    }
};