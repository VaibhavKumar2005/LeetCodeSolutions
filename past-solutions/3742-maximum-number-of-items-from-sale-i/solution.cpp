class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int maxFactor = 0;
        int minPrice = INT_MAX;

        for (const auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, item[1]);
        }


        vector<int> freq(maxFactor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        vector<int> mult(maxFactor + 1, 0);
        for (int f = 1; f <= maxFactor; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= maxFactor; m += f) {
                mult[f] += freq[m];
            }
        }

        vector<int> dp(budget + 1, 0);
        for (const auto& item : items) {
            int f = item[0];
            int w = item[1];
            int v = mult[f]; 
            if (w > budget) continue;

            for (int b = budget; b >= w; --b) {
                dp[b] = max(dp[b], dp[b - w] + v);
            }
        }

        int ans = 0;
        for (int b = 0; b <= budget; ++b) {
            ans = max(ans, dp[b] + (budget - b) / minPrice);
        }

        return ans;
    }
};
