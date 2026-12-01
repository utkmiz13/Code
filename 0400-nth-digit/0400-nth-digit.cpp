
class Solution {
public:
    int findNthDigit(int n) {
        long long len = 1;
        long long count = 9;
        long long start = 1;

        // Find the group containing nth digit
        while (n > len * count) {
            n -= len * count;
            len++;
            count *= 10;
            start *= 10;
        }

        // Find the actual number
        start += (n - 1) / len;

        // Find the required digit
        string num = to_string(start);

        return num[(n - 1) % len] - '0';
    }
};
