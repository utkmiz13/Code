
class Solution {
public:
    vector<string> findWords(vector<string>& words) {
        vector<string> ans;

        string row1 = "qwertyuiop";
        string row2 = "asdfghjkl";
        string row3 = "zxcvbnm";

        for (string word : words) {
            int row = 0;
            bool valid = true;

            for (char ch : word) {
                ch = tolower(ch);

                if (row1.find(ch) != string::npos) {
                    if (row == 0) row = 1;
                    else if (row != 1) valid = false;
                }
                else if (row2.find(ch) != string::npos) {
                    if (row == 0) row = 2;
                    else if (row != 2) valid = false;
                }
                else {
                    if (row == 0) row = 3;
                    else if (row != 3) valid = false;
                }

                if (!valid) break;
            }

            if (valid) ans.push_back(word);
        }

        return ans;
    }
};
