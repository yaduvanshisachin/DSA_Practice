#include<bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, size;

    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);

	    iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (x == parent[x]) 
            return x; 
        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);

        if(pu == pv) return;

        if(size[pu] < size[pv]) 
            swap(pu, pv);
        
        parent[pv] = pu;
        size[pu] += size[pv];
    }
};

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        
        DSU dsu(n);

        // merge mismatch pairs
        for (int i = 0; i < n/2; i++) {
            int a = nums[i];
            int b = nums[n-1-i];

            if(a != b) {
                dsu.unite(a, b);
            }
        }

        // count distinct components
        int ans = 0;
        for(int x : nums) {
            if(dsu.find(x) == x) {
                ans += dsu.size[x] - 1;
            }
        }

        return ans;
    }
};