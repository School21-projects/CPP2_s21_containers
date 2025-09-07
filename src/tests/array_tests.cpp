#include <gtest/gtest.h>
#include "../s21_containersplus.h"

// Тесты для конструкторов и присваивания
TEST(ArrayTest, DefaultConstructor) {
    s21::array<int, 5> arr;
    EXPECT_EQ(arr.size(), 5);
    EXPECT_FALSE(arr.empty());
}

TEST(ArrayTest, InitializerListConstructor) {
    std::array<int, 3> arr = {1, 2, 3};
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTest, CopyConstructor) {
    std::array<int, 3> arr1 = {4, 5, 6};
    std::array<int, 3> arr2(arr1);
    
    EXPECT_EQ(arr1[0], arr2[0]);
    EXPECT_EQ(arr1[1], arr2[1]);
    EXPECT_EQ(arr1[2], arr2[2]);
}

TEST(ArrayTest, MoveConstructor) {
    std::array<int, 3> arr1 = {7, 8, 9};
    std::array<int, 3> arr2(std::move(arr1));
    
    EXPECT_EQ(arr2[0], 7);
    EXPECT_EQ(arr2[1], 8);
    EXPECT_EQ(arr2[2], 9);
}

TEST(ArrayTest, AssignmentOperator) {
    std::array<int, 3> arr1 = {1, 2, 3};
    std::array<int, 3> arr2;
    arr2 = arr1;
    
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
}

//Тесты для доступа к элементам
TEST(ArrayTest, AtMethod) {
    std::array<int, 3> arr = {10, 20, 30};
    
    EXPECT_EQ(arr.at(0), 10);
    EXPECT_EQ(arr.at(2), 30);
    EXPECT_THROW(arr.at(3), std::out_of_range);
}

TEST(ArrayTest, SubscriptOperator) {
    std::array<int, 3> arr = {5, 10, 15};
    
    EXPECT_EQ(arr[0], 5);
    EXPECT_EQ(arr[2], 15);
    arr[1] = 20;
    EXPECT_EQ(arr[1], 20);
}

TEST(ArrayTest, FrontMethod) {
    std::array<int, 3> arr = {7, 8, 9};
    
    EXPECT_EQ(arr.front(), 7);
    arr.front() = 10;
    EXPECT_EQ(arr.front(), 10);
}

TEST(ArrayTest, BackMethod) {
    std::array<int, 3> arr = {1, 2, 3};
    
    EXPECT_EQ(arr.back(), 3);
    arr.back() = 30;
    EXPECT_EQ(arr.back(), 30);
}

TEST(ArrayTest, DataMethod) {
    std::array<int, 3> arr = {100, 200, 300};
    int* ptr = arr.data();
    
    EXPECT_EQ(*ptr, 100);
    EXPECT_EQ(*(ptr + 2), 300);
}

// Тесты для итераторов
TEST(ArrayTest, BeginEnd) {
    std::array<int, 3> arr = {3, 6, 9};
    
    int sum = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 18);
}

TEST(ArrayTest, CBeginCEnd) {
    const std::array<int, 3> arr = {2, 4, 6};
    
    int product = 1;
    for (auto it = arr.cbegin(); it != arr.cend(); ++it) {
        product *= *it;
    }
    EXPECT_EQ(product, 48);
}

TEST(ArrayTest, RBeginREnd) {
    std::array<int, 4> arr = {1, 2, 3, 4};
    
    std::string s;
    for (auto it = arr.rbegin(); it != arr.rend(); ++it) {
        s += std::to_string(*it);
    }
    EXPECT_EQ(s, "4321");
}

TEST(ArrayTest, CRBeginCREnd) {
    const std::array<int, 4> arr = {5, 10, 15, 20};
    
    int count = 0;
    for (auto it = arr.crbegin(); it != arr.crend(); ++it) {
        count += *it;
    }
    EXPECT_EQ(count, 50);
}

TEST(ArrayTest, IteratorArithmetic) {
    std::array<int, 5> arr = {1, 2, 3, 4, 5};
    
    auto it1 = arr.begin();
    auto it2 = arr.begin() + 3;
    EXPECT_EQ(it2 - it1, 3);
    EXPECT_EQ(*it1, 1);
    EXPECT_EQ(*it2, 4);
}

// Тесты для методов емкости
TEST(ArrayTest, EmptyMethod) {
    std::array<int, 0> empty_arr;
    std::array<int, 3> non_empty_arr;
    
    EXPECT_TRUE(empty_arr.empty());
    EXPECT_FALSE(non_empty_arr.empty());
}

TEST(ArrayTest, SizeMethod) {
    std::array<int, 5> arr;
    EXPECT_EQ(arr.size(), 5);
}

TEST(ArrayTest, MaxSizeMethod) {
    std::array<int, 10> arr;
    EXPECT_EQ(arr.max_size(), 10);
}

//Тесты для операций
TEST(ArrayTest, FillMethod) {
    std::array<int, 4> arr;
    arr.fill(42);
    
    for (int val : arr) {
        EXPECT_EQ(val, 42);
    }
}

TEST(ArrayTest, SwapMethod) {
    std::array<int, 3> arr1 = {1, 2, 3};
    std::array<int, 3> arr2 = {4, 5, 6};
    
    arr1.swap(arr2);
    
    EXPECT_EQ(arr1[0], 4);
    EXPECT_EQ(arr1[2], 6);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[2], 3);
}

// Тесты для сравнений
TEST(ArrayTest, EqualityOperator) {
    std::array<int, 3> arr1 = {1, 2, 3};
    std::array<int, 3> arr2 = {1, 2, 3};
    std::array<int, 3> arr3 = {4, 5, 6};
    
    EXPECT_TRUE(arr1 == arr2);
    EXPECT_FALSE(arr1 == arr3);
}

TEST(ArrayTest, LessThanOperator) {
    std::array<int, 3> arr1 = {1, 2, 3};
    std::array<int, 3> arr2 = {1, 2, 4};
    
    EXPECT_TRUE(arr1 < arr2);
    EXPECT_FALSE(arr2 < arr1);
}
/*
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}*/
