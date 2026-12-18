#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    using ll = long long;
    int n;
    ll dp[1001];

    ll solve(int l, int k, vector<ll>& prefixNums, vector<ll>& prefixCost) {

        if (l == n) return 0;

        if (dp[l] != -1) {
            return dp[l];
        }

        ll best = LLONG_MAX;

        ll costBeforeStart  = (l > 0) ? prefixCost[l-1] : 0;
        ll remainingCostSum = prefixCost[n-1] - costBeforeStart; //[l...n-1] ka cost sum milgaya

        for (int r = l; r < n; r++) {
            ll subarrayCostSum = prefixCost[r] - costBeforeStart; //l...r ka cost sum
            
            //current subarray l...r = X+Y
            ll currSubArrayCost = (prefixNums[r] * subarrayCostSum) + (k * remainingCostSum);

            best = min(best, currSubArrayCost + solve(r+1, k, prefixNums, prefixCost));
        }

        return dp[l] = best;
    }

    ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();

        vector<ll> prefixNums(n);
        vector<ll> prefixCost(n);

        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];

        for(int i = 1; i < n; i++) {
            prefixNums[i] = prefixNums[i-1] + nums[i];
            prefixCost[i] = prefixCost[i-1] + cost[i];
        }

        memset(dp, -1, sizeof(dp));

        return solve(0, k, prefixNums, prefixCost);
    }
};