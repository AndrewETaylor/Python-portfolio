// =====================================================================
//  ADS103  --  Sorting algorithms + empirical Big-O benchmark.
//
//  Implements bubble, insertion, selection, merge, quick and heap sort
//  from scratch, verifies each produces a sorted array, then times them
//  on growing random inputs so you can SEE O(n^2) vs O(n log n).
//
//  This nails the "select efficient, optimised algorithms" outcome.
//
//  Build:  g++ -std=c++17 -O2 sorting_benchmark.cpp -o sorting_benchmark
//  Run:    ./sorting_benchmark
// =====================================================================
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>
#include <string>
#include <functional>

using std::vector;

// ---- O(n^2) family ----------------------------------------------------
void bubble_sort(vector<int>& a) {
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < a.size() - i; ++j)
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;               // early exit if already sorted
    }
}

void insertion_sort(vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

void selection_sort(vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[j] < a[min_idx]) min_idx = j;
        std::swap(a[i], a[min_idx]);
    }
}

// ---- O(n log n) family ------------------------------------------------
void merge_sort(vector<int>& a) {
    if (a.size() < 2) return;
    size_t mid = a.size() / 2;
    vector<int> left(a.begin(), a.begin() + mid);
    vector<int> right(a.begin() + mid, a.end());
    merge_sort(left);
    merge_sort(right);
    size_t i = 0, j = 0, k = 0;
    while (i < left.size() && j < right.size())
        a[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < left.size())  a[k++] = left[i++];
    while (j < right.size()) a[k++] = right[j++];
}

void quick_sort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[lo + (hi - lo) / 2];     // middle pivot avoids worst case on sorted data
    int i = lo, j = hi;
    while (i <= j) {
        while (a[i] < pivot) ++i;
        while (a[j] > pivot) --j;
        if (i <= j) { std::swap(a[i], a[j]); ++i; --j; }
    }
    quick_sort(a, lo, j);
    quick_sort(a, i, hi);
}
void quick_sort(vector<int>& a) { if (!a.empty()) quick_sort(a, 0, (int)a.size() - 1); }

void heapify(vector<int>& a, size_t n, size_t i) {
    size_t largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) { std::swap(a[i], a[largest]); heapify(a, n, largest); }
}
void heap_sort(vector<int>& a) {
    size_t n = a.size();
    for (size_t i = n / 2; i-- > 0; ) heapify(a, n, i);
    for (size_t i = n; i-- > 1; ) { std::swap(a[0], a[i]); heapify(a, i, 0); }
}

// ---- benchmarking helpers --------------------------------------------
vector<int> random_vector(size_t n, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 1'000'000);
    vector<int> v(n);
    for (int& x : v) x = dist(rng);
    return v;
}

bool is_sorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) if (a[i - 1] > a[i]) return false;
    return true;
}

double time_ms(const std::function<void(vector<int>&)>& sort_fn, vector<int> data) {
    auto t0 = std::chrono::high_resolution_clock::now();
    sort_fn(data);
    auto t1 = std::chrono::high_resolution_clock::now();
    if (!is_sorted(data)) { std::cerr << "  !! sort produced unsorted output\n"; }
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

int main() {
    struct Algo { std::string name; std::function<void(vector<int>&)> fn; bool quadratic; };
    vector<Algo> algos = {
        {"bubble",    bubble_sort,    true },
        {"insertion", insertion_sort, true },
        {"selection", selection_sort, true },
        {"merge",     merge_sort,     false},
        {"quick",     [](vector<int>& a){ quick_sort(a); }, false},
        {"heap",      heap_sort,      false},
    };

    vector<size_t> sizes = {1000, 4000, 16000, 64000};

    std::cout << "Timing (milliseconds) on random data -- lower is better.\n";
    std::cout << "O(n^2) sorts are skipped for the largest sizes.\n\n";

    std::cout << std::left << std::setw(12) << "algorithm";
    for (size_t n : sizes) std::cout << std::right << std::setw(11) << ("n=" + std::to_string(n));
    std::cout << "\n" << std::string(12 + 11 * sizes.size(), '-') << "\n";

    for (const auto& algo : algos) {
        std::cout << std::left << std::setw(12) << algo.name;
        for (size_t n : sizes) {
            if (algo.quadratic && n > 16000) {           // don't wait forever on O(n^2)
                std::cout << std::right << std::setw(11) << "skipped";
                continue;
            }
            double ms = time_ms(algo.fn, random_vector(n, 42));
            std::cout << std::right << std::setw(11) << std::fixed << std::setprecision(2) << ms;
        }
        std::cout << "\n";
    }

    std::cout << "\nAs n grows 4x, O(n^2) times grow ~16x while O(n log n) times grow ~4x.\n";
    return 0;
}
