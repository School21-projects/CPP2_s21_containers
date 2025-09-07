#include <gtest/gtest.h>

#include "../s21_containers.h"

TEST(S21ListTest, DefaultConstructor) {
  s21::list<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(S21ListTest, ParameterizedConstructor) {
  s21::list<int> list(5);
  EXPECT_EQ(list.size(), 5);
  for (auto it = list.begin(); it != list.end(); it++) {
    EXPECT_EQ(*it, 0);
  }
}

TEST(S21ListTest, InitializerConstructor) {
  s21::list<char> list = {'1', '2', '3'};
  EXPECT_EQ(list.size(), 3);
  auto it = list.begin();
  EXPECT_EQ(*it++, '1');
  EXPECT_EQ(*it++, '2');
  EXPECT_EQ(*it, '3');
}

TEST(S21ListTest, CopiedConstructor) {
  s21::list<int> list = {1, 2, 3};
  s21::list<int> list_2(list);
  EXPECT_EQ(list_2.size(), 3);
  auto it = list_2.begin();
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it++, 2);
  EXPECT_EQ(*it, 3);
}

TEST(S21ListTest, MovedConstructor) {
  s21::list<int> list = {1, 2, 3};
  s21::list<int> list_2(std::move(list));
  EXPECT_EQ(list_2.size(), 3);
  EXPECT_TRUE(list.empty());
}

TEST(S21ListTest, PushBackAndBack) {
  s21::list<int> list;
  list.push_back(10);
  list.push_back(20);
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.back(), 20);
}

TEST(S21ListTest, PushFrontAndFront) {
  s21::list<int> list;
  list.push_front(30);
  list.push_front(40);
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 40);
}

TEST(S21ListTest, PopBack) {
  s21::list<int> list = {1, 2, 3};
  list.pop_back();
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.back(), 2);
}

TEST(S21ListTest, PopFront) {
  s21::list<int> list = {1, 2, 3};
  list.pop_front();
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.front(), 2);
}

TEST(S21ListTest, Insert) {
  s21::list<int> list = {1, 3};
  auto it = list.begin();
  ++it;
  list.insert(it, 2);
  std::vector<int> expected = {1, 2, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
}

TEST(S21ListTest, Erase) {
  s21::list<int> list = {1, 2, 3};
  auto it = list.begin();
  ++it;
  list.erase(it);
  std::vector<int> expected = {1, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
}

TEST(S21ListTest, Clear) {
  s21::list<int> list = {1, 2, 3};
  list.clear();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(S21ListTest, Swap) {
  s21::list<int> list1 = {1, 2};
  s21::list<int> list2 = {3, 4, 5};
  list1.swap(list2);
  std::vector<int> expected1 = {3, 4, 5};
  std::vector<int> expected2 = {1, 2};
  size_t i = 0;
  for (int val : list1) {
    EXPECT_EQ(val, expected1[i++]);
  }
  i = 0;
  for (int val : list2) {
    EXPECT_EQ(val, expected2[i++]);
  }
}

TEST(S21ListTest, Unique) {
  s21::list<int> list = {1, 1, 2, 2, 3};
  list.unique();
  std::vector<int> expected = {1, 2, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
}

TEST(S21ListTest, Reverse) {
  s21::list<int> list = {1, 2, 3};
  list.reverse();
  std::vector<int> expected = {3, 2, 1};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
}

TEST(S21ListTest, Sort) {
  s21::list<int> list = {3, 1, 2};
  list.sort();
  std::vector<int> expected = {1, 2, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
}

TEST(S21ListTest, Merge) {
  s21::list<int> list = {1, 3, 5};
  s21::list<int> list_2 = {2, 4, 6};
  list.merge(list_2);
  std::vector<int> expected = {1, 2, 3, 4, 5, 6};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_TRUE(list_2.empty());
}

TEST(S21ListTest, EraseOutOfRange) {
  s21::list<int> list = {1, 2, 3};
  auto it = list.begin();
  ++it;
  list.erase(it);
  auto it_end = list.end();
  EXPECT_THROW(list.erase(it_end), std::out_of_range);
}

TEST(S21ListTest, EraseLastElement) {
  s21::list<int> list = {1};
  auto it = list.begin();
  list.erase(it);
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(S21ListTest, MergeWithEmptyList) {
  s21::list<int> list = {1, 2, 3};
  s21::list<int> list_2;
  list.merge(list_2);
  std::vector<int> expected = {1, 2, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_TRUE(list_2.empty());
}

TEST(S21ListTest, MergeWithRemainingElements) {
  s21::list<int> list = {1, 3, 5};
  s21::list<int> list_2 = {2, 4};
  list.merge(list_2);

  std::vector<int> expected = {1, 2, 3, 4, 5};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_TRUE(list_2.empty());
}

TEST(S21ListTest, MergeWithEmptyListFirst) {
  s21::list<int> list;
  s21::list<int> list_2 = {1, 2, 3};
  list.merge(list_2);
  std::vector<int> expected = {1, 2, 3};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_TRUE(list_2.empty());
}

TEST(S21ListTest, UniqueWithDuplicatesAtEnd) {
  s21::list<int> list = {1, 2, 2};
  list.unique();
  EXPECT_EQ(list.size(), 2);
  EXPECT_EQ(list.back(), 2);
  auto it = list.begin();
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it, 2);
}

TEST(S21ListTest, InsertMany) {
  s21::list<int> list = {1, 4, 5};
  auto it = list.begin();
  it++;
  list.insert_many(it, 2, 3);
  std::vector<int> expected = {1, 2, 3, 4, 5};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_EQ(list.size(), 5);
}

TEST(S21ListTest, InsertManyBack) {
  s21::list<int> list = {1, 2, 3};
  list.insert_many_back(4, 5, 6);
  std::vector<int> expected = {1, 2, 3, 4, 5, 6};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_EQ(list.size(), 6);
}

TEST(S21ListTest, InsertManyFront) {
  s21::list<int> list = {4, 5, 6};
  list.insert_many_front(1, 2, 3);
  std::vector<int> expected = {3, 2, 1, 4, 5, 6};
  size_t i = 0;
  for (int val : list) {
    EXPECT_EQ(val, expected[i++]);
  }
  EXPECT_EQ(list.size(), 6);
}

TEST(S21ListTest, PopBackOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.pop_back(), std::out_of_range);
}

TEST(S21ListTest, PopFrontOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(S21ListTest, FrontOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.front(), std::out_of_range);
}

TEST(S21ListTest, BackOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.back(), std::out_of_range);
}

/*
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}*/
