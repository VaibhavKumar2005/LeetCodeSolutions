class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        long long minPrice = LLONG_MAX;

        for (const auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        vector<int> mult(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                mult[f] += freq[m];
            }
        }

        vector<pair<long long, int>> boosted;
        boosted.reserve(n);
        long long limit = 2 * minPrice;

        for (const auto& item : items) {
            int f = item[0];
            long long p = item[1];
            int c = mult[f] - 1; 
            if (c > 0 && p < limit) {
                boosted.push_back({p, c});
            }
        }

        sort(boosted.begin(), boosted.end());

        long long rem = budget;
        long long ans = 0;

        for (const auto& [p, c] : boosted) {
            if (rem < p) break;
            long long take = min((long long)c, rem / p);
            ans += 2 * take;
            rem -= take * p;
        }

        ans += rem / minPrice;
        return ans;
    }
};
