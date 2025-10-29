// // #include<stdio.h>
// // int knapsack(int c, int weight[], int value[], int n){
// //     int dp[n+1][c+1];
// //     for (int i = 0; i < n; i++){
// //         for (int j = 0; i < c; i++){
// //             if(i==0||c==0){
// //                 dp[i][c]=0;
// //             }
// //         }    
        
// //     }
    
// //     return;
// // }
// // int main(){
// //     int value[] = {60,100,120};
// //     int weight[] = {10,20,30};
// //     int capacity = 50;
// //     int n = sizeof(value)/sizeof(value[0]);
// //     printf("");
// //     return 0;
// // }

// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// // Helper function to find the maximum of two integers
// int max(int a, int b) {
//     return (a > b) ? a : b;
// }

// // Algorithm: DP-01-KNAPSACK
// // Time Complexity: O(N * W) (Pseudo-polynomial)
// int zero_one_knapsack(int capacity, const int weights[], const int values[], int n) {
//     // 1. Initialize DP Table: DP[N+1][W+1]
//     // DP[i][w] = max value using the first 'i' items with max capacity 'w'
    
//     // Allocate memory for the 2D array (N+1 rows, W+1 columns)
//     int **DP = (int **)malloc((n + 1) * sizeof(int *));
//     if (DP == NULL) {
//         perror("Failed to allocate memory for DP table rows");
//         return -1;
//     }
//     for (int i = 0; i <= n; i++) {
//         // calloc initializes the memory to zero
//         DP[i] = (int *)calloc(capacity + 1, sizeof(int)); 
//         if (DP[i] == NULL) {
//             perror("Failed to allocate memory for DP table columns");
//             // Clean up already allocated memory before returning
//             for (int j = 0; j < i; j++) free(DP[j]);
//             free(DP);
//             return -1;
//         }
//     }

//     // 2. Build Table (Bottom-Up)
//     for (int i = 1; i <= n; i++) {
//         int current_weight = weights[i - 1]; // Item index is i-1
//         int current_value = values[i - 1];   

//         for (int w = 1; w <= capacity; w++) {
//             // Case C: If item i can fit
//             if (current_weight <= w) {
//                 // max( [Include item i], [Exclude item i] )
//                 DP[i][w] = max(
//                     current_value + DP[i - 1][w - current_weight], // Include: Current value + best value from remaining capacity
//                     DP[i - 1][w]                                   // Exclude: Best value without current item
//                 );
//             } 
//             // Case D: Item i is too heavy
//             else {
//                 // Value is the same as the previous row (excluding item i)
//                 DP[i][w] = DP[i - 1][w];
//             }
//         }
//     }

//     // 3. Result: The maximum value is DP[N][W]
//     int max_value = DP[n][capacity];
    
//     // Clean up allocated memory
//     for (int i = 0; i <= n; i++) {
//         free(DP[i]);
//     }
//     free(DP);

//     // 4. Return result
//     return max_value;
// }

// int main() {
//     const int CAPACITY = 50;
//     const int NUM_ITEMS = 3;

//     const int weights_01[] = {10, 20, 30};
//     const int values_01[] = {60, 100, 120};

//     printf("--- 4b. 0/1 Knapsack (Dynamic Programming) ---\n");
//     printf("Capacity (W): %d\n", CAPACITY);
//     printf("Items: (10, 60), (20, 100), (30, 120)\n\n");
    
//     double start_time_01 = (double)clock() / CLOCKS_PER_SEC;
//     int max_value_01 = zero_one_knapsack(CAPACITY, weights_01, values_01, NUM_ITEMS);
//     double end_time_01 = (double)clock() / CLOCKS_PER_SEC;

//     printf("-> Max Value (0/1 DP): %d\n", max_value_01);
//     printf("-> Execution Time: %.6lf seconds\n", end_time_01 - start_time_01);
    
//     return 0;
// }

#include <stdio.h>
#include <time.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int knapSack(int W, int wt[], int val[], int n) {
    int i, w;
    int K[n + 1][W + 1];

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                K[i][w] = 0;
            else if (wt[i - 1] <= w)
                K[i][w] = max(val[i - 1] + K[i - 1][w - wt[i - 1]], K[i - 1][w]);
            else
                K[i][w] = K[i - 1][w];
        }
    }

    return K[n][W];
}

int main() {
    int n, W, i;
    clock_t start, end;
    double cpu_time_used;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int val[n], wt[n];

    printf("Enter value and weight of each item:\n");
    for (i = 0; i < n; i++) {
        scanf("%d %d", &val[i], &wt[i]);
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    start = clock();
    int result;
    for (int i = 0; i < n; i++){
        result = knapSack(W, wt, val, n);
    }
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nMaximum value in Knapsack = %d\n", result);
    printf("Execution Time: %f seconds\n", cpu_time_used);

    return 0;
}

