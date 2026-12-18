// Sorting.h - sorting algorithms
//   mergeSort     (recursion, O(n log n)) -> recommendations, trending, top rated
//   insertionSort (O(n^2) but great for small lists) -> search results by year
#ifndef SORTING_H
#define SORTING_H

#include "Movie.h"

struct ScoredMovie {                    // a movie id together with a number we sort by
    int id;                             // movie id
    double score;                       // match score / popularity / rating / year
};

// merges two sorted halves arr[left..mid] and arr[mid+1..right] into one (biggest score first)
inline void mergeHalves(ScoredMovie arr[], int left, int mid, int right) {
    ScoredMovie temp[MAX_ID];           // temporary array to build the merged result
    int i = left;                       // pointer in the left half
    int j = mid + 1;                    // pointer in the right half
    int k = 0;                          // pointer in the temp array
    while (i <= mid && j <= right) {    // while both halves still have items
        if (arr[i].score >= arr[j].score) {    // left item is bigger (or equal)
            temp[k] = arr[i];           // take it
            i++;
        } else {                        // right item is bigger
            temp[k] = arr[j];           // take it
            j++;
        }
        k++;
    }
    while (i <= mid) {                  // copy what is left of the left half
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= right) {                // copy what is left of the right half
        temp[k] = arr[j];
        j++;
        k++;
    }
    for (int x = 0; x < k; x++) {       // copy the merged result back into the original array
        arr[left + x] = temp[x];
    }
}

// MERGE SORT (recursive): split in half, sort each half, merge them. Result: descending order.
inline void mergeSort(ScoredMovie arr[], int left, int right) {
    if (left >= right) return;          // base case: 0 or 1 item is already sorted
    int mid = (left + right) / 2;       // middle position
    mergeSort(arr, left, mid);          // sort the left half
    mergeSort(arr, mid + 1, right);     // sort the right half
    mergeHalves(arr, left, mid, right); // merge the two sorted halves
}

// INSERTION SORT: take each item and insert it into its correct place on the left. Descending.
inline void insertionSort(ScoredMovie arr[], int n) {
    for (int i = 1; i < n; i++) {       // start from the second item
        ScoredMovie key = arr[i];       // item we want to place
        int j = i - 1;                  // look at the item before it
        while (j >= 0 && arr[j].score < key.score) {   // while the earlier item is smaller
            arr[j + 1] = arr[j];        // shift it one step right
            j--;
        }
        arr[j + 1] = key;               // drop the key into the gap
    }
}

#endif
