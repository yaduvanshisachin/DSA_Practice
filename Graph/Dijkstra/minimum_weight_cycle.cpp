#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    using pii = pair<int, int>;
    
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        // code here
        int ans = INT_MAX;
        int V = adj.size();
        
        //try removing all edge between u-->v
        for (int u = 0; u < V; u++) {
            for (auto edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                
                vector<int> dist(V, 1e9);
                
                priority_queue<pii, vector<pii>, greater<pii>> pq;
                
                dist[u] = 0;
                pq.push({0, u});
                
                while (!pq.empty()) {
                    auto [d, node] = pq.top();
                    pq.pop();
                    
                    if (d != dist[node]) continue;
                    
                    // removed node appeared again
                    for (auto &e : adj[node]) {
                        int ngbr = e[0];
                        int wt = e[1];
                        
                        if (node == u && ngbr == v && wt == w ||
                            node == v && ngbr == u && wt == w) {
                            
                            continue;    
                        }
                        
                        // relax
                        if(dist[ngbr] > d + wt) {
                            dist[ngbr] = d + wt;
                            pq.push({dist[ngbr], ngbr});
                        }
                    }
                }
                
                if (dist[v] != 1e9)
                    ans = min(ans, dist[v] + w);
            }
        }
        
        return ans;
    }
};