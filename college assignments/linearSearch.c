#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;  // random numbers
    }
}

int main() {
    int n, key;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    
    int *arr = (int*) malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    generateRandomArray(arr, n);
    key = arr[rand() % n];   // pick a random element to search
    
    clock_t start = clock();
    for (int i = 0; i < 1000; i++){
        // int pos = linearSearch(arr, n, key);
        generateRandomArray(arr,n);
    }
    
    // int pos = linearSearch(arr, n, key);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 1000.0;
    printf("Time taken for Linear Search of %d elements: %f ms\n", n, time_taken);

    free(arr);
    return 0;
}

