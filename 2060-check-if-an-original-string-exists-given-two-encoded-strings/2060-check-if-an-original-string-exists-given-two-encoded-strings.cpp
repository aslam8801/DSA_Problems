
class Solution {
public:
    map<tuple<int, int, int>, bool> dp;

    bool dfs(int i, int j, int diff, string &s1, string &s2) {

        int n = s1.size();
        int m = s2.size();

        if (i == n && j == m) {
            return diff == 0;
        }

        auto state = make_tuple(i, j, diff);

        if (dp.count(state)) {
            return dp[state];
        }

        // Process digits in s1
        if (i < n && isdigit(s1[i])) {

            int num = 0;

            for (int k = i; k < n && k < i + 3 && isdigit(s1[k]); k++) {

                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // Process digits in s2
        if (j < m && isdigit(s2[j])) {

            int num = 0;

            for (int k = j; k < m && k < j + 3 && isdigit(s2[k]); k++) {

                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // s1 has extra unmatched characters
        if (diff > 0) {

            if (j < m && isalpha(s2[j])) {

                if (dfs(i, j + 1, diff - 1, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // s2 has extra unmatched characters
        else if (diff < 0) {

            if (i < n && isalpha(s1[i])) {

                if (dfs(i + 1, j, diff + 1, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // Both sides are aligned
        else {

            if (i < n && j < m &&
                isalpha(s1[i]) &&
                isalpha(s2[j]) &&
                s1[i] == s2[j]) {

                if (dfs(i + 1, j + 1, 0, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        return dp[state] = false;
    }

    bool possiblyEquals(string s1, string s2) {

        dp.clear();

        return dfs(0, 0, 0, s1, s2);
    }
};
