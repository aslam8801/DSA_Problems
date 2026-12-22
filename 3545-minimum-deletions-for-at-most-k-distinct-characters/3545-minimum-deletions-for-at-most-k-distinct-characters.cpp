class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char ch : s) {
            freq[ch - 'a']++;
        }

        sort(freq.rbegin(), freq.rend());

        int ans = 0;

        for (int i = k; i < 26; i++) {
            ans += freq[i];
        }

        return ans;
    }
};