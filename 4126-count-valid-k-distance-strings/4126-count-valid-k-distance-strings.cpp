class Solution {
public:
    int countValidStrings(int n, int k) {
        long long mod = pow(10, 9) + 7;
        long long first = 1;
        long long second = 1;
        int power_first = k; 
        int power_second = n - k;  

        for (int i = 0; i < power_first; i++) {
            first = (first * 26) % mod;
        }
        for (int j = 0; j < power_second; j++) {
            second = (second * 25) % mod;
        }

        return (first * second) % mod;
    }
};