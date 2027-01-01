#include<bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, sz;
public:
    DSU(int n) {
        parent.resize(n+1);
        sz.assign(n, 1);

        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if(x == parent[x])
            return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);

        if(pu == pv) return;

        if(sz[u] < sz[v]) {
            swap(pu, pv);
        }   

        parent[pv] = pu;
        sz[pu] += sz[pv];
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();

        DSU dsu(n);

        for(auto &p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> mp; // group --> indices
        for(int i = 0; i < n; i++) {
            mp[dsu.find(i)].push_back(i);
        }

        for(auto &[group_id, indices] : mp) {
            vector<char> chars; //chars in each group/component

            for(int idx : indices) {
                chars.push_back(s[idx]);
            }

            sort(chars.begin(), chars.end());

            for(int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i]; //replace char at ith index
            }
        }

        return s;
    }
};

// group swappable indices
// sort list of chars in each group
// for each group, place smallest char to smallest index ... 
