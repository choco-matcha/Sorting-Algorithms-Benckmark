#include <bits/stdc++.h>
#include <fstream>
#include <chrono>
using namespace std;

const int RUNS = 5;
const bool READ_FROM_STDIN = false;
const vector<int> THRESHOLDS = {5, 10, 20};

/* Function to sort array using insertion sort */
void insertionSort(vector<int>& vec, int left, int right)
{
    for (int i = left + 1; i <= right; ++i) {
        int key = vec[i];
        int j = i - 1;

        while (j >= left && vec[j] > key) {
            vec[j + 1] = vec[j];
            j = j - 1;
        }
        vec[j + 1] = key;
    }
}

/* Function to sort array using merge sort */
void merge(vector<int>& vec, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> leftVec(n1), rightVec(n2);

    for (i = 0; i < n1; i++)
        leftVec[i] = vec[left + i];
    for (j = 0; j < n2; j++)
        rightVec[j] = vec[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (leftVec[i] <= rightVec[j]) {
            vec[k] = leftVec[i];
            i++;
        } else {
            vec[k] = rightVec[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        vec[k] = leftVec[i];
        i++;
        k++;
    }

    while (j < n2) {
        vec[k] = rightVec[j];
        j++;
        k++;
    }
}

void mergeSort(vector<int>& vec, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(vec, left, mid);
        mergeSort(vec, mid + 1, right);
        merge(vec, left, mid, right);
    }
}

/* HYBRID MERGE SORT (Q2)*/
/* when subarray size < threshold, use insertion sort instead*/
void mergeSortHybrid(vector<int>& vec, int left, int right, int threshold) {
    if (left >= right) return;

    if (right - left + 1 < threshold)
    {
        insertionSort(vec, left, right);
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortHybrid(vec, left, mid, threshold);
    mergeSortHybrid(vec, mid + 1, right, threshold);
    merge(vec, left, mid, right);
}

/* Function to sort array using quick sort */
int medianOfThree(vector<int>& vec, int low, int high) {
    int mid = low + (high - low) / 2;

    if (vec[low] > vec[mid])
        swap(vec[low], vec[mid]);

    if (vec[low] > vec[high])
        swap(vec[low], vec[high]);

    if (vec[mid] > vec[high])
        swap(vec[mid], vec[high]);

    return mid;
}

int partition(vector<int>& vec, int low, int high) {
    int pivotIndex = medianOfThree(vec, low, high);

    swap(vec[pivotIndex], vec[high]);

    int pivot = vec[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (vec[j] <= pivot) {
            i++;
            swap(vec[i], vec[j]);
        }
    }

    swap(vec[i + 1], vec[high]);
    return i + 1;
}

void quickSort(vector<int>& vec, int low, int high) {
    if (low < high) {
        int pi = partition(vec, low, high);

        quickSort(vec, low, pi - 1);
        quickSort(vec, pi + 1, high);
    }
}

/* Hybrid Quick Sort (Q2)*/
/* when subarray size < threshold, use insertion sort instead*/

void quickSortHybrid(vector<int>& vec, int low, int high,  int threshold) {
    if (low >= high) return;

    if (high - low + 1 < threshold)
    {
        insertionSort(vec, low, high);
        return;
    }

    int pi = partition(vec, low, high);
    quickSortHybrid(vec, low, pi - 1, threshold);
    quickSortHybrid(vec, pi + 1, high, threshold);
}


/* Quick Sort 3-Way (Dutch National Flag) - handles duplicates in O(n log n) */
/* Added to fix O(n^2) worst case on duplicate-heavy inputs */
void quickSort3Way(vector<int>& vec, int low, int high) {
    if (low >= high) return;

    int lt = low, gt = high, i = low;
    int pivot = vec[low + (high - low) / 2];

    while (i <= gt) {
        if      (vec[i] < pivot) swap(vec[lt++], vec[i++]);
        else if (vec[i] > pivot) swap(vec[i],    vec[gt--]);
        else                     i++;
    }

    quickSort3Way(vec, low,    lt - 1);
    quickSort3Way(vec, gt + 1, high);
}

/* Q4 -> The standard sort() function in C++ algorithm library */
void stdSort(vector<int>& vec) {
    sort(vec.begin(), vec.end());
}


/* 7. RADIX SORT  (Q5 —> speed-up for large inputs)*/

void radixSort(vector<int>& vec) {
    if (vec.empty()) return;

    int maxVal = *max_element(vec.begin(), vec.end());

    int n = vec.size();
    vector<int> output(n);

    for (int shift = 0; shift < 32; shift += 8) {
        int count[256] = {};

        for (int i = 0; i < n; i++)
            count[(vec[i] >> shift) & 0xFF]++;

        for (int i = 1; i < 256; i++)
            count[i] += count[i - 1];

        for (int i = n - 1; i >= 0; i--) {
            int byte = (vec[i] >> shift) & 0xFF;
            output[--count[byte]] = vec[i];
        }

        swap(vec, output);
    }
}


/* Read input from file */
vector<int> readFromFile(const string& filename) {
    vector<int> vec;
    ifstream in(filename.c_str());

    if (!in)
    {
        cerr << "Warning: cannot open file " << filename << endl;
        return vec;
    }

    int x;
    while (in >> x) vec.push_back(x);
    in.close();
    return vec;
}

/* Read input from stdin */
vector<int> readFromStdin() {
    vector<int> vec;
    int x;

    while (cin >> x) {
        vec.push_back(x);
    }

    return vec;
}

bool isSorted(const vector<int>& vec) {
    for (int i = 1; i < (int)vec.size(); i++)
        if (vec[i - 1] > vec[i]) return false;
    return true;
}

template<typename Func>
long long benchmark(const vector<int>& original, Func sortFunc) {
    long long total = 0;
    for (int r = 0; r < RUNS; r++) {
        vector<int> tmp = original;
        auto t0 = chrono::high_resolution_clock::now();
        sortFunc(tmp);
        auto t1 = chrono::high_resolution_clock::now();
        total += chrono::duration_cast<chrono::microseconds>(t1 - t0).count();

        if (r == 0 && !isSorted(tmp)) {
            cerr << "  !! Sort result is WRONG !!" << endl;
        }
    }
    return total / RUNS;
}

int main(int argc, char* argv[])
{
    /*Input files (Q3)*/
    vector<string> files;
    vector<int> sizes = {10000, 50000, 100000, 150000};
    vector<string> types = {"random", "sorted", "reverse", "duplicates", "almostsorted"};

    for (int n : sizes)
        for (const string& t : types)
            files.push_back("input/" + t + "_" + to_string(n) + ".in");


    /*Q4 : large inputs */
    files.push_back("input/random_1000000.in");
    files.push_back("input/reverse_1000000.in");
    files.push_back("input/mediankiller_1000000.in");

    ofstream out("results.csv");
    if (!out) { cerr << "Cannot open results.csv" << endl; return 1; }
    out << "filename,algorithm,threshold,time_us\n";

    for (const string& filename : files) {
        vector<int> original;

        if (READ_FROM_STDIN) {
            original = readFromStdin();
        } else {
            original = readFromFile(filename);
        }

        if (original.empty()) continue;

        int n = original.size();
        cout << "Processing: " << filename << " (n=" << n << ")" << endl;

        /* 1. Insertion Sort */
        if (n <= 10000) {
            long long t = benchmark(original, [&](vector<int>& v) {
                insertionSort(v, 0, v.size() - 1);
            });
            out << filename << ",InsertionSort,N/A," << t << "\n";
            cout << "  InsertionSort: " << t << " us" << endl;
        }

        /* 2. Merge Sort */
        {
            long long t = benchmark(original, [&](vector<int>& v) {
                mergeSort(v, 0, v.size() - 1);
            });
            out << filename << ",MergeSort,N/A," << t << "\n";
            cout << "  MergeSort: " << t << " us" << endl;
        }

        /* 3. Hybrid Merge Sort */
        if (n < 1000000) {
            for (int thr : THRESHOLDS) {
                long long t = benchmark(original, [&](vector<int>& v) {
                    mergeSortHybrid(v, 0, v.size() - 1, thr);
                });
                out << filename << ",MergeSortHybrid," << thr << "," << t << "\n";
                cout << "  MergeSortHybrid (thr=" << thr << "): " << t << " us" << endl;
            }
        }

        /* 4. Quick Sort */
        {
            long long t = benchmark(original, [&](vector<int>& v) {
                quickSort(v, 0, v.size() - 1);
            });
            out << filename << ",QuickSort,N/A," << t << "\n";
            cout << "  QuickSort: " << t << " us" << endl;
        }

        /* Hybrid Quick Sort */
        if (n < 1000000) {
            for (int thr : THRESHOLDS) {
                long long t = benchmark(original, [&](vector<int>& v) {
                    quickSortHybrid(v, 0, v.size() - 1, thr);
                });
                out << filename << ",QuickSortHybrid," << thr << "," << t << "\n";
                cout << "  QuickSortHybrid (thr=" << thr << "): " << t << " us" << endl;
            }
        }

        /* Quick Sort 3-Way */
        {
            long long t = benchmark(original, [&](vector<int>& v) {
                quickSort3Way(v, 0, v.size() - 1);
            });
            out << filename << ",QuickSort3Way,N/A," << t << "\n";
            cout << "  QuickSort3Way: " << t << " us" << endl;
        }

        /*6. std::sort (Q4) */
        {
            long long t = benchmark(original, [&](vector<int>& v) {
                stdSort(v);
            });
            out << filename << ",StdSort,N/A," << t << "\n";
            cout << "  StdSort: " << t << " us" << endl;
        }

        /* 7. Radix Sort (Q5) */
        {
            long long t = benchmark(original, [&](vector<int>& v) {
                radixSort(v);
            });
            out << filename << ",RadixSort,N/A," << t << "\n";
            cout << "  RadixSort: " << t << " us" << endl;
        }

        cout << endl;
    }

    out.close();
    cout << "Done! Results written to results.csv" << endl;
    return 0;
}
