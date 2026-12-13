class Solution {
public:
    int maxProduct(int n) {
        int firstD = 0;
        int secondD = 0;

        while(n > 0){
            int digit = n % 10;
            n /= 10;

            if(digit > firstD){
                secondD = firstD;
                firstD = digit;
            }
            else if(digit > secondD){
                secondD = digit;
            }
        }
        return firstD * secondD;
    }
};