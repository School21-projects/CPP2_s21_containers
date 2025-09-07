#include <gtest/gtest.h>

#include "../s21_containers.h"

TEST(S21StackTest, DefaultConstructor) {
  s21::stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(S21StackTest, InitializerConstructor) {
  s21::stack<int> s = {1, 2, 3};
  EXPECT_EQ(s.size(), 3);
  EXPECT_EQ(s.top(), 3);
}

TEST(S21StackTest, CopiedConstructor) {
  s21::stack<int> s = {1, 2, 3};
  s21::stack<int> s_copy(s);
  EXPECT_EQ(s_copy.size(), 3);
  EXPECT_EQ(s_copy.top(), 3);
}

TEST(S21StackTest, MovedConstructor) {
  s21::stack<int> s = {1, 2, 3};
  s21::stack<int> s_copy(std::move(s));
  EXPECT_EQ(s_copy.size(), 3);
  EXPECT_TRUE(s.empty());
}

TEST(S21StackTest, PushAndTop) {
  s21::stack<int> s;
  s.push(10);
  s.push(20);
  EXPECT_EQ(s.size(), 2);
  EXPECT_EQ(s.top(), 20);
}

TEST(S21StackTest, PopAndTop) {
  s21::stack<int> s = {10, 20, 30};
  s.pop();
  EXPECT_EQ(s.size(), 2);
  EXPECT_EQ(s.top(), 20);
}

TEST(S21StackTest, Swap) {
  s21::stack<int> s1 = {1, 2};
  s21::stack<int> s2 = {3, 4, 5};
  s1.swap(s2);
  EXPECT_EQ(s1.size(), 3);
  EXPECT_EQ(s2.size(), 2);
  EXPECT_EQ(s1.top(), 5);
  EXPECT_EQ(s2.top(), 2);
}

TEST(S21StackTest, InsertManyBack) {
  s21::stack<int> s;
  s.insert_many_back(1, 2, 3);
  EXPECT_EQ(s.size(), 3);
  EXPECT_EQ(s.top(), 3);
}

TEST(S21StackTest, TopOnEmptyStack) {
  s21::stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(S21StackTest, PopOnEmptyStack) {
  s21::stack<int> s;
  EXPECT_THROW(s.pop(), std::out_of_range);
}

// int main(int argc, char **argv) {
//   ::testing::InitGoogleTest(&argc, argv);
//   return RUN_ALL_TESTS();
// }
