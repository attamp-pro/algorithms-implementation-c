#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;  // random numbers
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

    // Sort before binary search
    qsort(arr, n, sizeof(int), compare);

    key = arr[rand() % n];   // pick a random element to search
    
    clock_t start = clock();
    for (int i = 0; i < 1000; i++){
        int pos = binarySearch(arr, n, key);
        generateRandomArray(arr,n);
    }
    
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 1000.0;
    printf("Time taken for Binary Search of %d elements: %f ms\n", n, time_taken);

    free(arr);
    return 0;
}

