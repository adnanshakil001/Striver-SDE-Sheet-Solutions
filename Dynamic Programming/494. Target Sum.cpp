class Solution {
public:
    const int MOD = 1e9 + 7;
  int perfectSum(vector<int>& arr, int K) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(K + 1, 0));
        if (arr[0] == 0) dp[0][0] = 2;
        else dp[0][0] = 1;
        if (arr[0] != 0 && arr[0] <= K) dp[0][arr[0]] = 1;
        for (int i = 1; i < n; i++) {
            for (int sum = 0; sum <= K; sum++) {
                int nottake = dp[i - 1][sum];
                int take = 0;
                if (arr[i] <= sum) take = dp[i - 1][sum - arr[i]];
                dp[i][sum]=(take+nottake) % MOD;
            }
        }
        return dp[n - 1][K];
    }

    int countPartitions(int n, int diff, vector<int>& arr) {
        int total = 0;
        for (auto& it : arr) total += it;
        if (total - diff < 0 || (total - diff) % 2) return 0;
        return perfectSum(arr, (total - diff) / 2);
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        return countPartitions(n, target, nums);
    }
};