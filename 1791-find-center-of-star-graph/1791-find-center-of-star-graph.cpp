class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_map<int, vector<int>> adjList;
        for(auto it: edges){
            adjList[it[0]].push_back(it[1]);
            adjList[it[1]].push_back(it[0]);
        }
        int maxDegree = 0;
        int centre = 0;
        for(auto& i: adjList){
            if(i.second.size() > maxDegree){
                maxDegree = i.second.size();
                centre = i.first;
            }
        }
        return centre;
    }
};