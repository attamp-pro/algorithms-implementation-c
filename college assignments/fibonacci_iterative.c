#include <stdio.h>

int iterativeFibonacci(int n) {
    if (n <= 1) return n;
    int prev = 0, curr = 1, next;
    for (int i = 2; i <= n; i++) {
        next = prev + curr;
        prev = curr;
        curr = next;
    }
    return curr;
}

int main() {
    int n;
    printf("Enter n: ");
    scanf("%d", &n);
    printf("Fibonacci(%d) = %d\n", n, iterativeFibonacci(n));
    return 0;
}

