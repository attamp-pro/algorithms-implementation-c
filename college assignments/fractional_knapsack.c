// // #include<stdio.h>
// // int main(){
// //     int n = 3;
// //     int weight[] = {10,20,30};
// //     int value[] = {60,100,120};
// //     int capacity = 50;
// //     float ratio[n];
// //     for (int i = 0; i < n; i++)
// //     {
// //         ratio[i] = value[i]/weight[i];
// //     }
// //     for (int i = 0; i < n; i++)
// //     {
// //         for (int j = i+1; j < n; j++)
// //         {
// //             if(ratio[i]<ratio[j]){
// //                 int tempR = ratio[i];
// //                 ratio[i] = ratio[j];
// //                 ratio[j] = tempR;

// //                 int tempW = weight[i];
// //                 weight[i] = weight[j];
// //                 weight[j] = tempW;

// //                 int tempV = value[i];
// //                 value[i] = value[j];
// //                 value[j] = tempV;
// //             }
// //         }
// //     }
// //     float total = 0;
// //     for (int i = 0; i < n; i++)
// //     {
// //         if (capacity==0)
// //         break;

// //         if(weight[i]<=capacity){
// //             capacity-=weight[i];
// //             total+=value[i];
// //         }
// //         else{
// //             total += ratio[i]*capacity;
// //             capacity = 0;
// //         }
// //     }
// //     printf("Maximum value = %f\n",total);
    
// //     return 0;;
// // }

// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// // Structure to represent an item
// typedef struct {
//     int weight;
//     int value;
// } Item;

// // Comparison function for qsort, sorting items by value-to-weight ratio (descending)
// // Time Complexity: O(N log N) is due to this sorting step.
// int compareItems(const void *a, const void *b) {
//     Item *itemA = (Item *)a;
//     Item *itemB = (Item *)b;

//     // Calculate Ratios: R = Value / Weight. 
//     // Use long double for precise floating-point comparison.
//     long double ratioA = (long double)itemA->value / itemA->weight;
//     long double ratioB = (long double)itemB->value / itemB->weight;

//     if (ratioA < ratioB) {
//         return 1; // ItemB comes first (higher ratio)
//     } else if (ratioA > ratioB) {
//         return -1; // ItemA comes first (higher ratio)
//     } else {
//         return 0; // Ratios are equal
//     }
// }

// // Algorithm: GREEDY-FRACTIONAL-KNAPSACK
// double fractional_knapsack(int capacity, Item items[], int n) {
//     // 1. Sort the items (O(N log N))
//     qsort(items, n, sizeof(Item), compareItems);

//     double totalValue = 0.0;
//     int remainingCapacity = capacity;
    
//     // 2. Iterate and Fill (O(N))
//     for (int i = 0; i < n; i++) {
//         if (remainingCapacity <= 0) {
//             break;
//         }

//         // Case A: Take the entire item
//         if (items[i].weight <= remainingCapacity) {
//             totalValue += items[i].value;
//             remainingCapacity -= items[i].weight;
//             printf("  - Took full item (Weight: %d, Value: %d)\n", items[i].weight, items[i].value);
//         } 
//         // Case B: Take a fraction
//         else {
//             double fraction = (double)remainingCapacity / items[i].weight;
//             totalValue += (double)items[i].value * fraction;
//             remainingCapacity = 0; // Knapsack is full
//             printf("  - Took fraction (%.2lf) of item (Weight: %d, Value: %d)\n", fraction, items[i].weight, items[i].value);
//         }
//     }

//     return totalValue;
// }


// int main() {
//     const int CAPACITY = 50;
//     const int NUM_ITEMS = 3;

//     // Items array (needs mutable array for qsort)
//     Item items_frac[] = {
//         {10, 60}, // (Weight: 10, Value: 60) -> Ratio 6.0
//         {20, 100},// (Weight: 20, Value: 100) -> Ratio 5.0
//         {30, 120} // (Weight: 30, Value: 120) -> Ratio 4.0
//     };

//     printf("Fractional Knapsack (Greedy) -\n");
//     printf("Capacity (W): %d\n\n", CAPACITY);
    
//     double start_time_frac = (double)clock() / CLOCKS_PER_SEC;
//     double max_value_frac = fractional_knapsack(CAPACITY, items_frac, NUM_ITEMS);
//     double end_time_frac = (double)clock() / CLOCKS_PER_SEC;

//     printf("\n-> Max Value (Fractional): %.2lf\n", max_value_frac);
//     printf("-> Execution Time: %.6lf seconds\n", end_time_frac - start_time_frac);
//     printf("-\n");

//     return 0;
// }


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Item {
    int value, weight;
    float ratio;
};

// Comparison function for sorting
int compare(const void *a, const void *b) {
    struct Item *i1 = (struct Item *)a;
    struct Item *i2 = (struct Item *)b;
    if (i2->ratio > i1->ratio) return 1;
    else if (i2->ratio < i1->ratio) return -1;
    else return 0;
}

float fractionalKnapsack(struct Item items[], int n, int capacity) {
    qsort(items, n, sizeof(struct Item), compare);
    float totalValue = 0.0;
    int i;

    for (i = 0; i < n; i++) {
        if (items[i].weight <= capacity) {
            totalValue += items[i].value;
            capacity -= items[i].weight;
        } else {
            totalValue += items[i].value * ((float)capacity / items[i].weight);
            break;
        }
    }

    return totalValue;
}

int main() {
    int n, capacity, i;
    clock_t start, end;
    double cpu_time_used;

    printf("Enter number of items: ");
    scanf("%d", &n);

    struct Item items[n];

    printf("Enter value and weight of each item:\n");
    for (i = 0; i < n; i++) {
        scanf("%d %d", &items[i].value, &items[i].weight);
        items[i].ratio = (float)items[i].value / items[i].weight;
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    start = clock();
    float maxValue;
    for (int i = 0; i < n; i++){
        maxValue = fractionalKnapsack(items, n, capacity);
    }
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nMaximum value in Knapsack = %.2f\n", maxValue);
    printf("Execution Time: %f seconds\n", cpu_time_used);

    return 0;
}
