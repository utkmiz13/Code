
class Solution {
public:
    string shortestCompletingWord(string licensePlate, vector<string>& words) {

        vector<int> need(26, 0);

        
        for (char c : licensePlate) {
            if (isalpha(c)) {
                c = tolower(c);
                need[c - 'a']++;
            }
        }

        string ans = "";

        for (string &word : words) {

            vector<int> freq(26, 0);

            
            for (char c : word) {
                freq[c - 'a']++;
            }

            bool valid = true;

            
            for (int i = 0; i < 26; i++) {
                if (freq[i] < need[i]) {
                    valid = false;
                    break;
                }
            }

            
            if (valid && (ans.empty() || word.size() < ans.size())) {
                ans = word;
            }
        }

        return ans;
    }
};
