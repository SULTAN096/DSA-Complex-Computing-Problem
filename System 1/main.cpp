#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <string>

using namespace std;
using namespace std::chrono;

/* ---------------- O(n^2) Sorting Algorithms ---------------- */

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIdx]) minIdx = j;
        swap(arr[i], arr[minIdx]);
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* ---------------- O(n log n) Sorting Algorithms ---------------- */

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// QuickSort using middle element as pivot to prevent Stack Overflow on large sorted arrays
void quickSort(vector<int>& arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[left + (right - left) / 2];
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++; j--;
        }
    }
    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

void heapify(vector<int>& arr, int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

/* ---------------- MAIN ---------------- */

int main() {
    ofstream file("results.csv");
    file << "Size,Algorithm,Case,Time_ms\n";

    // Specified sizes up to 400,000
    vector<int> sizes = {1000, 2000, 5000, 10000, 50000, 100000, 250000, 400000};

    for (int n : sizes) {
        cout << "\nTesting size: " << n << "..." << endl;

        vector<int> randomData(n), reverseData(n);
        for (int i = 0; i < n; i++) {
            randomData[i] = rand() % 1000000;
            reverseData[i] = n - i;
        }

        auto benchmark = [&](string name, string type, vector<int> arr, auto func) {
            auto start = high_resolution_clock::now();
            func(arr);
            auto end = high_resolution_clock::now();
            double ms = duration_cast<nanoseconds>(end - start).count() / 1e6;
            
            file << n << "," << name << "," << type << "," << ms << "\n";
            cout << "  " << name << " (" << type << "): " << ms << " ms" << endl;
        };

        // Average Case (Random Data)
        benchmark("MergeSort", "Average", randomData, [&](vector<int>& v) { mergeSort(v, 0, n - 1); });
        benchmark("HeapSort", "Average", randomData, [&](vector<int>& v) { heapSort(v); });
        benchmark("QuickSort", "Average", randomData, [&](vector<int>& v) { quickSort(v, 0, n - 1); });
        benchmark("BubbleSort", "Average", randomData, [&](vector<int>& v) { bubbleSort(v); });
        benchmark("SelectionSort", "Average", randomData, [&](vector<int>& v) { selectionSort(v); });
        benchmark("InsertionSort", "Average", randomData, [&](vector<int>& v) { insertionSort(v); });

        // Worst Case (Reverse Sorted Data)
        benchmark("MergeSort", "Worst", reverseData, [&](vector<int>& v) { mergeSort(v, 0, n - 1); });
        benchmark("HeapSort", "Worst", reverseData, [&](vector<int>& v) { heapSort(v); });
        benchmark("QuickSort", "Worst", reverseData, [&](vector<int>& v) { quickSort(v, 0, n - 1); });
        benchmark("BubbleSort", "Worst", reverseData, [&](vector<int>& v) { bubbleSort(v); });
        benchmark("SelectionSort", "Worst", reverseData, [&](vector<int>& v) { selectionSort(v); });
        benchmark("InsertionSort", "Worst", reverseData, [&](vector<int>& v) { insertionSort(v); });
    }

    file.close();
    cout << "\nBenchmark Finished. Data saved to results.csv" << endl;
    return 0;
}