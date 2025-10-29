#include <stdio.h>
#include <string.h>

int memo[1000];

int topDownFibonacci(int n) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = topDownFibonacci(n - 1) + topDownFibonacci(n - 2);
    return memo[n];
}

int main() {
    int n;
    printf("Enter n: ");
    scanf("%d", &n);
    memset(memo, -1, sizeof(memo));
    printf("Fibonacci(%d) = %d\n", n, topDownFibonacci(n));
    return 0;
}

