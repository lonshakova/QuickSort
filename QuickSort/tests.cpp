#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include "QuickSort.h"  

TEST(SortTest, EmptyArray) {
    int* arr = nullptr;
    sort(arr, arr, [](int a, int b) { return a < b; });
    SUCCEED();  
}

TEST(SortTest, SingleElement) {
    int arr[] = { 42 };
    sort(arr, arr + 1, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 42);
}

TEST(SortTest, TwoElements) {
    int arr[] = { 5, 2 };
    sort(arr, arr + 2, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 2);
    EXPECT_EQ(arr[1], 5);
}

TEST(SortTest, TwoElementsAlreadySorted) {
    int arr[] = { 1, 2 };
    sort(arr, arr + 2, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
}

TEST(SortTest, ThreeElements) {
    int arr[] = { 3, 1, 2 };
    sort(arr, arr + 3, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(SortTest, ThreeElementsAllEqual) {
    int arr[] = { 5, 5, 5 };
    sort(arr, arr + 3, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 5);
    EXPECT_EQ(arr[1], 5);
    EXPECT_EQ(arr[2], 5);
}

TEST(SortTest, SortedArray) {
    int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    sort(arr, arr + 10, [](int a, int b) { return a < b; });
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], i + 1);
    }
}

TEST(SortTest, ReverseSortedArray) {
    int arr[] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    sort(arr, arr + 10, [](int a, int b) { return a < b; });
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], i + 1);
    }
}

TEST(SortTest, AllEqualElements) {
    int arr[] = { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
    sort(arr, arr + 10, [](int a, int b) { return a < b; });
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], 7);
    }
}

TEST(SortTest, AlternatingPattern) {
    int arr[] = { 1, 0, 1, 0, 1, 0, 1, 0, 1, 0 };
    sort(arr, arr + 10, [](int a, int b) { return a < b; });
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr[i], 0);
    }
    for (int i = 5; i < 10; ++i) {
        EXPECT_EQ(arr[i], 1);
    }
}

TEST(SortTest, NegativeNumbers) {
    int arr[] = { -5, -10, -1, -100, 0, 5, 10 };
    sort(arr, arr + 7, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], -100);
    EXPECT_EQ(arr[1], -10);
    EXPECT_EQ(arr[2], -5);
    EXPECT_EQ(arr[3], -1);
    EXPECT_EQ(arr[4], 0);
    EXPECT_EQ(arr[5], 5);
    EXPECT_EQ(arr[6], 10);
}

TEST(SortTest, DoubleArray) {
    double arr[] = { 3.14, 1.41, 2.71, 1.73, 0.58 };
    sort(arr, arr + 5, [](double a, double b) { return a < b; });
    EXPECT_DOUBLE_EQ(arr[0], 0.58);
    EXPECT_DOUBLE_EQ(arr[1], 1.41);
    EXPECT_DOUBLE_EQ(arr[2], 1.73);
    EXPECT_DOUBLE_EQ(arr[3], 2.71);
    EXPECT_DOUBLE_EQ(arr[4], 3.14);
}

TEST(SortTest, CharArray) {
    char arr[] = { 'z', 'a', 'c', 'b', 'y' };
    sort(arr, arr + 5, [](char a, char b) { return a < b; });
    EXPECT_EQ(arr[0], 'a');
    EXPECT_EQ(arr[1], 'b');
    EXPECT_EQ(arr[2], 'c');
    EXPECT_EQ(arr[3], 'y');
    EXPECT_EQ(arr[4], 'z');
}

TEST(SortTest, StringArray) {
    std::string arr[] = { "banana", "apple", "cherry", "date", "elderberry" };
    sort(arr, arr + 5, [](const std::string& a, const std::string& b) {
        return a < b;
        });
    EXPECT_EQ(arr[0], "apple");
    EXPECT_EQ(arr[1], "banana");
    EXPECT_EQ(arr[2], "cherry");
    EXPECT_EQ(arr[3], "date");
    EXPECT_EQ(arr[4], "elderberry");
}

TEST(SortTest, StringArrayByLength) {
    std::string arr[] = { "longest", "short", "tiny", "medium" };
    sort(arr, arr + 4, [](const std::string& a, const std::string& b) {
        return a.length() < b.length();
        });
    EXPECT_EQ(arr[0], "tiny");
    EXPECT_EQ(arr[1], "short");
    EXPECT_EQ(arr[2], "medium");
    EXPECT_EQ(arr[3], "longest");
}

TEST(SortTest, DescendingOrder) {
    int arr[] = { 5, 2, 8, 1, 9 };
    sort(arr, arr + 5, [](int a, int b) { return a > b; });  
    EXPECT_EQ(arr[0], 9);
    EXPECT_EQ(arr[1], 8);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 2);
    EXPECT_EQ(arr[4], 1);
}

TEST(SortTest, AbsoluteValueComparator) {
    int arr[] = { -5, 3, -1, 2, -4 };
    sort(arr, arr + 5, [](int a, int b) {
        return abs(a) < abs(b);
        });
    EXPECT_EQ(arr[0], -1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr[3], -4);
    EXPECT_EQ(arr[4], -5);
}

TEST(SortTest, ComparatorFunctionPointer) {
    int arr[] = { 5, 2, 8, 1, 9 };
    auto comp = [](int a, int b) { return a < b; };
    sort(arr, arr + 5, comp);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 8);
    EXPECT_EQ(arr[4], 9);
}

struct FunctorComparator {
    bool operator()(int a, int b) const {
        return a < b;
    }
};

TEST(SortTest, FunctorComparator) {
    int arr[] = { 5, 2, 8, 1, 9 };
    FunctorComparator comp;
    sort(arr, arr + 5, comp);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 8);
    EXPECT_EQ(arr[4], 9);
}

class ThresholdBoundaryTest : public ::testing::TestWithParam<int> {};

TEST_P(ThresholdBoundaryTest, VariousSizes) {
    int size = GetParam();
    std::vector<int> arr(size);

    for (int i = 0; i < size; ++i) {
        arr[i] = size - i;
    }

    sort(arr.data(), arr.data() + size, [](int a, int b) { return a < b; });

    for (int i = 0; i < size; ++i) {
        EXPECT_EQ(arr[i], i + 1);
    }
}

INSTANTIATE_TEST_SUITE_P(
    SizeTests,
    ThresholdBoundaryTest,
    ::testing::Values(0, 1, 2, 3, 4, 5, 10, 15, 16, 17, 20, 31, 32, 33, 50, 100)
);


TEST(SortTest, RandomDataComparison) {
    const int size = 1000;
    std::vector<int> arr1(size);
    std::vector<int> arr2(size);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000000);

    for (int i = 0; i < size; ++i) {
        int val = dis(gen);
        arr1[i] = val;
        arr2[i] = val;
    }

    sort(arr1.data(), arr1.data() + size, [](int a, int b) { return a < b; });

    std::sort(arr2.begin(), arr2.end());

    EXPECT_EQ(arr1, arr2);
}

TEST(SortTest, LargeArrayStress) {
    const int size = 10000;
    std::vector<int> arr(size);

    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % size; 
    }

    sort(arr.data(), arr.data() + size, [](int a, int b) { return a < b; });

    for (int i = 0; i < size - 1; ++i) {
        EXPECT_LE(arr[i], arr[i + 1]);
    }
}


TEST(QuickSortTest, BasicTest) {
    int arr[] = { 5, 2, 8, 1, 9 };
    quickSort(arr, arr + 5, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 8);
    EXPECT_EQ(arr[4], 9);
}

TEST(QuickSortTest, ThresholdBoundary) {
   
    const int sizes[] = { 15, 16, 17, 31, 32, 33 };

    for (int size : sizes) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; ++i) {
            arr[i] = size - i;
        }

        quickSort(arr.data(), arr.data() + size, [](int a, int b) { return a < b; });

        for (int i = 0; i < size; ++i) {
            EXPECT_EQ(arr[i], i + 1);
        }
    }
}

TEST(MedianOfThreeTest, AllCases) {
    auto comp = [](int a, int b) { return a < b; };

    int a = 1, b = 2, c = 3;
    EXPECT_EQ(medianOfThree(&a, &b, &c, comp), 2);

    a = 3, b = 1, c = 2;
    EXPECT_EQ(medianOfThree(&a, &b, &c, comp), 2);

    a = 2, b = 3, c = 1;
    EXPECT_EQ(medianOfThree(&a, &b, &c, comp), 2);

    a = 1, b = 1, c = 2;
    EXPECT_EQ(medianOfThree(&a, &b, &c, comp), 1);

    a = 1, b = 2, c = 2;
    EXPECT_EQ(medianOfThree(&a, &b, &c, comp), 2);
}

TEST(InsertionSortTest, BasicTest) {
    int arr[] = { 5, 2, 8, 1, 9 };
    insertionSort(arr, arr + 5, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 8);
    EXPECT_EQ(arr[4], 9);
}


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}