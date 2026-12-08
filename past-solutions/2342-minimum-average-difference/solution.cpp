class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }

        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIdx = 0;

        for (int i = 0; i < n; ++i) {
            prefixSum += nums[i];
            long long leftAvg = prefixSum / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : (totalSum - prefixSum) / (n - i - 1);
            long long diff = abs(leftAvg - rightAvg);

            if (diff == 0) return i;
            if (diff < minDiff) {
                minDiff = diff;
                bestIdx = i;
            }
        }

        return bestIdx;
    }
};
