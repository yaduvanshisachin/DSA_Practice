#include<bits/stdc++.h>
using namespace std;

class Solution_GFG {
public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int n = adj.size();
        
        vector<int> indegree(n);
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                indegree[v]++;
            }
        }
        
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }
        
        vector<set<int>> ancestor(n);
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            for (auto &v : adj[node]) {
                ancestor[v].insert(node);
                
                // ancestor of node will also be ancestor of all v's
                for (int x : ancestor[node]) {
                    ancestor[v].insert(x);
                }
                indegree[v]--;
                if (indegree[v] == 0) 
                    q.push(v);
            }
        }
        vector<vector<int>> ans;
        for(auto st : ancestor) {
            ans.push_back(vector<int>(st.begin(), st.end()));
        }
        return ans;
    }
};

int main() {
    Solution_GFG sol;

    vector<vector<int>> adj = {{4}, {2}, {}, {}, {1, 3}};
    vector<vector<int>> result = sol.findAncestors(adj);

    for (auto it : result) {
        for (int x : it) {
            cout << x << " ";
        }
        cout << "\n";
    }

    return 0;
}