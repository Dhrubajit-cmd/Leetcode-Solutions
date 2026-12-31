#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.length();
        int n = p.length();
        
        // dp[j] represents whether s[0...i-1] matches p[0...j-1]
        vector<bool> dp(n + 1, false);
        dp[0] = true; // Empty string matches empty pattern

        // Base case: empty string s matching patterns like a*, a*b*, etc.
        for (int j = 2; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[j] = dp[j - 2];
            }
        }

        for (int i = 1; i <= m; i++) {
            bool prevDiag = dp[0]; // Stores dp[i-1][j-1]
            dp[0] = false;         // Non-empty string cannot match empty pattern
            
            for (int j = 1; j <= n; j++) {
                bool temp = dp[j]; // Save dp[i-1][j] before overwriting
                
                if (p[j - 1] == '*') {
                    // Case 1: '*' matches 0 occurrences of preceding element -> dp[i][j-2]
                    bool zeroOccurrences = dp[j - 2];
                    
                    // Case 2: '*' matches 1+ occurrences -> preceding char matches s[i-1] AND dp[i-1][j]
                    bool oneOrMoreOccurrences = (p[j - 2] == '.' || p[j - 2] == s[i - 1]) && temp;
                    
                    dp[j] = zeroOccurrences || oneOrMoreOccurrences;
                } else if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                    // Direct character or '.' match -> inherit from dp[i-1][j-1]
                    dp[j] = prevDiag;
                } else {
                    dp[j] = false;
                }
                
                prevDiag = temp;
            }
        }

        return dp[n];
    }
};
