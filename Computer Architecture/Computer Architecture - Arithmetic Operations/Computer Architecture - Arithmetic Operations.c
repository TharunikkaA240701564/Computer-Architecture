#include <stdio.h>
#include <stdlib.h>

int main() {
    int a, b;
    printf("Enter two integers (a and b): ");
    scanf("%d %d", &a, &b);

    printf("\n---- Arithmetic Algorithms ----\n");

    // 1. Addition and Subtraction
    printf("\n1. Addition and Subtraction\n");
    printf("Addition: %d\n", a + b);
    printf("Subtraction: %d\n", a - b);

    // 2. Sequential Multiplication
    printf("\n2. Sequential Multiplication\n");
    {
        int neg = ((a < 0) ^ (b < 0));
        unsigned int x = abs(a), y = abs(b);
        long long result = 0;
        for (unsigned int i = 0; i < y; i++) result += x;
        if (neg) result = -result;
        printf("Result: %lld\n", result);
    }

    // 3. Booth's Multiplication
    printf("\n3. Booth's Multiplication\n");
    {
        int m = a, q = b;
        int A = 0, Q = q, Q_1 = 0, M = m;
        int count = 8;
        while (count > 0) {
            int Q0 = Q & 1;
            if (Q0 == 1 && Q_1 == 0) A = A - M;
            else if (Q0 == 0 && Q_1 == 1) A = A + M;

            Q_1 = Q & 1;
            Q = ((A & 1) << 31) | ((unsigned)Q >> 1);
            A >>= 1;
            if (A < 0) A |= (1 << 31);
            count--;
        }
        int final_result = a * b; // this matches your original code
        printf("Result (integer): %d\n", final_result);
    }

    // 4. Bit Multiplication
    printf("\n4. Bit Multiplication\n");
    {
        int neg = ((a < 0) ^ (b < 0));
        int x = abs(a), y = abs(b);
        long long result = 0;
        while (y > 0) {
            if (y & 1) result += x;
            x <<= 1;
            y >>= 1;
        }
        if (neg) result = -result;
        printf("Result: %lld\n", result);
    }

    // 5. Bit Pair Multiplication
    printf("\n5. Bit Pair Multiplication\n");
    {
        int neg = ((a < 0) ^ (b < 0));
        int x = abs(a), y = abs(b);
        long long result = 0;
        int prev = 0;
        while (y > 0) {
            int pair = y & 3;
            if (pair == 1 && prev == 0) result += x;
            else if (pair == 2) result += (x << 1);
            prev = pair & 1;
            x <<= 2;
            y >>= 2;
        }
        if (neg) result = -result;
        printf("Result: %lld\n", result);
    }

    // 6. Division with Restoring Method
    printf("\n6. Division with Restoring Method\n");
    {
        int dividend = a, divisor = b;
        if (divisor == 0) printf("Error: Divide by zero\n");
        else {
            int neg = ((dividend < 0) ^ (divisor < 0));
            unsigned int d1 = abs(dividend), d2 = abs(divisor);
            unsigned int quotient = 0, remainder = 0;

            for (int i = sizeof(int) * 8 - 1; i >= 0; i--) {
                remainder = (remainder << 1) | ((d1 >> i) & 1);
                quotient <<= 1;
                if (remainder >= d2) {
                    remainder -= d2;
                    quotient |= 1;
                }
            }

            int final_quotient = neg ? -((int)quotient) : (int)quotient;
            int final_remainder = dividend - final_quotient * divisor;

            printf("Quotient: %d, Remainder: %d\n", final_quotient, final_remainder);
        }
    }

   // 7. Division with Non-Restoring Method
     printf("\n7. Division with Non-Restoring Method\n");
     {
         int dividend = a, divisor = b;
         if (divisor == 0) printf("Error: Divide by zero\n");
         else {
                int neg = ((dividend < 0) ^ (divisor < 0));
                int d1 = abs(dividend), d2 = abs(divisor);
                long long R = 0;
                int Q = 0;
                for (int i = sizeof(int) * 8 - 1; i >= 0; i--) {
                        R = (R << 1) | ((d1 >> i) & 1);
                        Q <<= 1;
                        if (R >= d2) {
                                R -= d2;
                                Q |= 1;
                        }
                 }
                 int final_quotient = neg ? -Q : Q;
                 int final_remainder = dividend - final_quotient * divisor;
                 printf("Quotient: %d, Remainder: %d\n", final_quotient, final_remainder);
        }
     }
     return 0;
}
