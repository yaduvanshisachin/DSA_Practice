#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> dp;

    int solve(int mask, int n, vector<int>& indegree, vector<vector<int>>& adj, vector<int>& score) {
        // all nodes are visited
        if(mask == (1 << n) - 1) 
            return 0;

        int pos = __builtin_popcount(mask) + 1;
        int best = 0;

        if (dp[mask] != -1) 
            return dp[mask];

        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) continue;

            if (indegree[i] != 0) continue;

            for (int &child : adj[i]) {
                indegree[child]--;
            }

            best = max(best, score[i]*pos + solve(mask | (1 << i), n, indegree, adj, score));

            // backtrack 
            for (int &child : adj[i]) {
                indegree[child]++;
            }
        }

        return dp[mask] = best;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        vector<vector<int>> adj(n);
        vector<int> indegree(n, 0);

        for (auto &e : edges) {
            int u = e[0], v = e[1];

            adj[u].push_back(v);
            indegree[v]++;
        } 

        dp.assign((1 << n) - 1, -1);
        
        return solve(0, n, indegree, adj, score);
    }
};

// Backtracking + DP + bitmask 
// recursive idea --> trying all posible orders