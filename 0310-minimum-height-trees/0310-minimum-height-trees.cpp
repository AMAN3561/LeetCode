class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if(n == 1) return {0};
        if(n == 2) return {0, 1};

        // build adj :
        vector<vector<int>> adj(n);

        vector<int> degree(n, 0);
        for(auto edge: edges){
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
            degree[u]++;
            degree[v]++;
        }

        queue<int> q;
        for(int i = 0; i<n; i++){
            if(degree[i] == 1){
                q.push(i);
            }
        }
        int remaining = n;
        // peeling off the tree layer by layer:
        while(remaining > 2){
            int size = q.size();
            remaining -= size;

            // update the degree of remaining nodes 
            for(int i = 0; i<size; i++){
                int leaf = q.front();
                q.pop();
                for(int nbr: adj[leaf]){
                    if(--degree[nbr] == 1){
                        q.push(nbr);
                    }
                }
            }
        }
        // the queue will be holding my centroids, i.e either 1 node or 2 node
        vector<int> ans;
        while(!q.empty()){
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};