#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include "QuickSort.h"

bool compare(int a, int b) { return a < b; }

int main() {
    const int MAX_LENGTH = 100;
    const int REPETITION_COUNT = 5000;

    std::ofstream file("THRESHOLD.csv");
    file << "count;insertion_avg_ns;quick_avg_ns\n";

    for (int size = 1; size <= MAX_LENGTH; size++) {
        std::vector<int> original_data(size);
        for (int i = 0; i < size; i++) original_data[i] = size - i;

        double insertion_total = 0, quick_total = 0;

        for (int rep = 0; rep < REPETITION_COUNT; rep++) {
            std::vector<int> data1 = original_data;
            auto start = std::chrono::high_resolution_clock::now();
            insertionSort(data1.data(), data1.data() + size, compare);
            auto end = std::chrono::high_resolution_clock::now();
            insertion_total += std::chrono::duration<double, std::nano>(end - start).count();

            std::vector<int> data2 = original_data;
            start = std::chrono::high_resolution_clock::now();
            sort(data2.data(), data2.data() + size, compare);
            end = std::chrono::high_resolution_clock::now();
            quick_total += std::chrono::duration<double, std::nano>(end - start).count();
        }

        file << size << ";"
            << insertion_total / REPETITION_COUNT << ";"
            << quick_total / REPETITION_COUNT << "\n";
    }

    file.close();
    return 0;
}