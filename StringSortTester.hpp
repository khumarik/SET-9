#pragma once

#include <chrono>
#include <functional>
#include <string>
#include <vector>

#include "comparison_counter.hpp"
#include "msd_radix_sort.hpp"
#include "standard_sorts.hpp"
#include "string_merge_sort.hpp"
#include "string_quick_sort.hpp"

namespace set9 {

enum class SortAlgorithm {
    StdQuick,
    StdMerge,
    StringQuick,
    StringMerge,
    MsdRadix,
    MsdRadixQuick
};

struct SortMetrics {
    double avgTimeMs = 0.0;
    double charComparisons = 0.0;
};

class StringSortTester {
public:
    explicit StringSortTester(int repeats = 5) : repeats_(repeats) {}

    SortMetrics measure(SortAlgorithm algo, std::vector<std::string> data) const {
        SortMetrics result{0.0, 0.0};
        for (int r = 0; r < repeats_; ++r) {
            auto copy = data;
            ComparisonCounter counter;
            counter.reset();

            const auto t0 = std::chrono::high_resolution_clock::now();
            run(algo, copy, counter);
            const auto t1 = std::chrono::high_resolution_clock::now();

            result.avgTimeMs += std::chrono::duration<double, std::milli>(t1 - t0).count();
            result.charComparisons += counter.charComparisons;
        }
        result.avgTimeMs /= repeats_;
        result.charComparisons /= repeats_;
        return result;
    }

    static bool isSorted(const std::vector<std::string>& a) {
        for (size_t i = 1; i < a.size(); ++i)
            if (a[i - 1] > a[i]) return false;
        return true;
    }

private:
    int repeats_;

    static void run(SortAlgorithm algo, std::vector<std::string>& a, ComparisonCounter& counter) {
        switch (algo) {
            case SortAlgorithm::StdQuick:
                StandardQuickSort::sort(a, counter);
                break;
            case SortAlgorithm::StdMerge:
                StandardMergeSort::sort(a, counter);
                break;
            case SortAlgorithm::StringQuick:
                StringQuickSort::sort(a);
                break;
            case SortAlgorithm::StringMerge:
                StringMergeSort::sort(a);
                break;
            case SortAlgorithm::MsdRadix:
                MsdRadixSort::sort(a, false);
                break;
            case SortAlgorithm::MsdRadixQuick:
                MsdRadixSort::sort(a, true);
                break;
        }
    }
};

} 
