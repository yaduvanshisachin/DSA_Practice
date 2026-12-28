#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] == 0) continue;

            int left = max(0, i - lights[i]);
            int right = min(n - 1, i + lights[i]); 

            diff[left]++;
            diff[right + 1]--;
        }

        // take prefix sum
        for (int i = 0; i < n; i++) {
            diff[i] += diff[i - 1];
        }

        int ans = 0;
        int i = 0;
        while (i < n) {
            if(diff[i] == 0) {
                i += 3;
                ans++; // installed new light at i+1

            } else {
                i++;
            }
        }

        return ans;
    }
};