class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 2), R(n, 2);
        L[0] = R[n - 1] = 1;

        for (int i = 2; i < n; ++i)
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
                L[i] = L[i - 1] + 1;

        for (int i = n - 3; i >= 0; --i)
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1])
                R[i] = R[i + 1] + 1;

        int ans = max(*max_element(L.begin(), L.end() - 1),
                      *max_element(R.begin() + 1, R.end())) + 1;

        for (int i = 1; i < n - 1; ++i) {
            int diff = nums[i + 1] - nums[i - 1];
            if (diff % 2 == 0) {
                int d = diff / 2;
                int l = (i > 1 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
                int r = (i < n - 2 && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
                ans = max(ans, l + 1 + r);
            }
        }
        return ans;
    }
};
