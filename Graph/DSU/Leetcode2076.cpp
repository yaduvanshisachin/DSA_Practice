#include<bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, sz;
public:
    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);

        if (pu == pv) return;

        if (sz[pu] < sz[pv])
            swap(pu, pv);

        parent[pv] = pu;
        sz[pu] += sz[pv];
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);

        vector<bool> result;

        for(auto &req : requests) {
            int u = req[0];
            int v = req[1];

            int pu = dsu.find(u);
            int pv = dsu.find(v);

            // Already in the same component
            if(pu == pv) {
                result.push_back(true);
                continue;
            }

            bool valid = true;

            // Check every restriction
            for(auto &r : restrictions) {
                int a = dsu.find(r[0]);
                int b = dsu.find(r[1]);

                // kya merging of pu and pv violate this restriction?
                if((pu == a && pv == b) || (pu == b && pv == a)) {
                    valid = false;
                    break;
                }
            }

            if(valid) {
                dsu.unite(pu, pv);
                result.push_back(true);
            }
            else {
                result.push_back(false);
            }
        }

        return result;
    }
};

