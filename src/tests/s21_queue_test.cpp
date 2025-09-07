#include <gtest/gtest.h>

#include "../s21_containers.h"

TEST(S21QueueTest, DefaultConstructor) {
  s21::queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0);
}

TEST(S21QueueTest, InitializerConstructor) {
  s21::queue<int> q = {1, 2, 3};
  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

TEST(S21QueueTest, CopiedConstructor) {
  s21::queue<int> q = {1, 2, 3};
  s21::queue<int> q_copy(q);
  EXPECT_EQ(q_copy.size(), 3);
  EXPECT_EQ(q_copy.front(), 1);
  EXPECT_EQ(q_copy.back(), 3);
}

TEST(S21QueueTest, MovedConstructor) {
  s21::queue<int> q = {1, 2, 3};
  s21::queue<int> q_copy(std::move(q));
  EXPECT_EQ(q_copy.size(), 3);
  EXPECT_TRUE(q.empty());
}

TEST(S21QueueTest, PushAndFront) {
  s21::queue<int> q;
  q.push(10);
  q.push(20);
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.front(), 10);
}

TEST(S21QueueTest, PushAndBack) {
  s21::queue<int> q;
  q.push(10);
  q.push(20);
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.back(), 20);
}

TEST(S21QueueTest, PopAndFront) {
  s21::queue<int> q = {10, 20, 30};
  q.pop();
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.front(), 20);
}

TEST(S21QueueTest, PopAndBack) {
  s21::queue<int> q = {10, 20, 30};
  q.pop();
  q.pop();
  EXPECT_EQ(q.size(), 1);
  EXPECT_EQ(q.back(), 30);
}

TEST(S21QueueTest, Swap) {
  s21::queue<int> q1 = {1, 2};
  s21::queue<int> q2 = {3, 4, 5};
  q1.swap(q2);
  EXPECT_EQ(q1.size(), 3);
  EXPECT_EQ(q2.size(), 2);
  EXPECT_EQ(q1.front(), 3);
  EXPECT_EQ(q2.front(), 1);
}

TEST(S21QueueTest, InsertManyBack) {
  s21::queue<int> q;
  q.insert_many_back(1, 2, 3);

  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

TEST(S21QueueTest, FrontOnEmptyQueueThrows) {
  s21::queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(S21QueueTest, BackOnEmptyQueueThrows) {
  s21::queue<int> q;
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(S21QueueTest, PopOnEmptyQueueThrows) {
  s21::queue<int> q;
  EXPECT_THROW(q.pop(), std::out_of_range);
}

/*
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}*/
