class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int maxVal = amount + 1;
        vector<int> dp(amount + 1, maxVal);
        dp[0] = 0;

        for (int a = 1; a <= amount; a++) {
            for (int coin : coins) {
                if (coin <= a) {
                    dp[a] = min(dp[a], 1 + dp[a - coin]);
                }
            }
        }
        return dp[amount] > amount ? -1 : dp[amount];
    }
};
