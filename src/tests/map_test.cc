#include <gtest/gtest.h>

#include "../s21_containers.h"

using namespace s21;

TEST(MapTest, DefaultConstructor) {
  map<int, std::string> m;
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MapTest, InitializerListConstructor) {
  map<int, int> m{{1, 10}, {2, 20}};
  EXPECT_EQ(m.size(), 2u);
  EXPECT_EQ(m.at(1), 10);
  EXPECT_EQ(m.at(2), 20);
}

TEST(MapTest, CopyConstructor) {
  map<int, int> m1{{1, 100}, {2, 200}};
  map<int, int> m2(m1);
  EXPECT_EQ(m2.size(), 2u);
  EXPECT_EQ(m2.at(1), 100);
  EXPECT_EQ(m2.at(2), 200);
}

TEST(MapTest, MoveConstructor) {
  map<int, int> m1{{1, 1}, {2, 2}};
  map<int, int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 2u);
  EXPECT_TRUE(m1.empty());
}

TEST(MapTest, CopyAssignment) {
  map<int, int> m1{{3, 30}};
  map<int, int> m2;
  m2 = m1;
  EXPECT_EQ(m2.at(3), 30);
}

TEST(MapTest, MoveAssignment) {
  map<int, int> m1{{1, 11}};
  map<int, int> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.at(1), 11);
  EXPECT_TRUE(m1.empty());
}

TEST(MapTest, ElementAccess) {
  map<std::string, int> m;
  m["x"] = 99;
  EXPECT_EQ(m.at("x"), 99);
  EXPECT_THROW(m.at("y"), std::out_of_range);
}

TEST(MapTest, InsertAndFind) {
  map<int, int> m;
  auto result = m.insert({5, 50});
  EXPECT_TRUE(result.second);
  EXPECT_EQ((*result.first).second, 50);
  EXPECT_TRUE(m.contains(5));
  EXPECT_EQ(m[5], 50);
}

TEST(MapTest, InsertOrAssign) {
  map<int, int> m;
  m.insert_or_assign(7, 77);
  EXPECT_EQ(m[7], 77);
  m.insert_or_assign(7, 88);
  EXPECT_EQ(m[7], 88);
}

TEST(MapTest, InsertMany) {
  map<int, int> m;
  auto res = m.insert_many(std::pair{1, 1}, std::pair{2, 2}, std::pair{3, 3});
  EXPECT_EQ(m.size(), 3u);
  for (const auto& p : res) EXPECT_TRUE(p.second);
}

TEST(MapTest, EraseAndClear) {
  map<int, int> m{{1, 10}, {2, 20}};
  m.erase(m.begin());
  EXPECT_EQ(m.size(), 1u);
  m.clear();
  EXPECT_TRUE(m.empty());
}

TEST(MapTest, Merge) {
  map<int, int> a{{1, 100}, {2, 200}};
  map<int, int> b{{2, 222}, {3, 300}};
  a.merge(b);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(b.size(), 0u);
  EXPECT_EQ(a.at(2), 200);
  EXPECT_EQ(a.at(3), 300);
}

TEST(MapTest, IterationOrder) {
  map<int, int> m;
  for (int i = 10; i >= 1; --i) m.insert({i, i});
  int expected = 1;
  for (auto it = m.begin(); it != m.end(); ++it, ++expected) {
    EXPECT_EQ((*it).first, expected);
  }
}

TEST(MapTest, Swap) {
  map<int, int> m1{{1, 100}, {2, 200}};
  map<int, int> m2{{3, 300}};
  m1.swap(m2);
  EXPECT_EQ(m1.size(), 1u);
  EXPECT_EQ(m2.size(), 2u);
  EXPECT_EQ(m1.at(3), 300);
  EXPECT_EQ(m2.at(1), 100);
}

TEST(MapTest, MoveOperator) {
  map<int, int> m1{{1, 1}, {2, 2}};
  map<int, int> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 2u);
  EXPECT_TRUE(m1.empty());
  EXPECT_EQ(m2[1], 1);
  EXPECT_EQ(m2[2], 2);
}

TEST(MapTest, InsertBalanceTest) {
  map<int, int> m;
  for (int i = 0; i < 1000; ++i) {
    m.insert({i, i * 2});
  }
  EXPECT_EQ(m.size(), 1000u);
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(m[i], i * 2);
  }
}

TEST(MapTest, InsertOrAssignWorks) {
  map<int, int> m;
  m.insert_or_assign(5, 50);
  EXPECT_EQ(m[5], 50);
  m.insert_or_assign(5, 55);
  EXPECT_EQ(m[5], 55);
}

TEST(MapTest, InsertManyMixed) {
  map<int, int> m;
  auto results =
      m.insert_many(std::pair{1, 10}, std::pair{2, 20}, std::pair{3, 30});
  EXPECT_EQ(m.size(), 3u);
  EXPECT_EQ(m[1], 10);
  EXPECT_EQ(m[2], 20);
  EXPECT_EQ(m[3], 30);
  for (const auto& [it, ok] : results) EXPECT_TRUE(ok);
}

TEST(MapTest, ClearAndEmpty) {
  map<int, int> m{{1, 1}, {2, 2}, {3, 3}};
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MapTest, SwapTest) {
  map<int, int> m1{{1, 10}, {2, 20}};
  map<int, int> m2{{3, 30}};
  m1.swap(m2);
  EXPECT_EQ(m1.size(), 1u);
  EXPECT_EQ(m2.size(), 2u);
  EXPECT_EQ(m1[3], 30);
  EXPECT_EQ(m2[1], 10);
  EXPECT_EQ(m2[2], 20);
}

TEST(MapTest, MergeTest) {
  map<int, int> a{{1, 100}, {2, 200}};
  map<int, int> b{{2, 222}, {3, 300}};
  a.merge(b);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(b.size(), 0u);
  EXPECT_EQ(a[1], 100);
  EXPECT_EQ(a[2], 200);
  EXPECT_EQ(a[3], 300);
}

TEST(MapTest, IteratorTraversal) {
  map<int, int> m;
  for (int i = 0; i < 5; ++i) m.insert({i, i});
  int expected = 0;
  for (auto it = m.begin(); it != m.end(); ++it, ++expected) {
    EXPECT_EQ((*it).first, expected);
    EXPECT_EQ((*it).second, expected);
  }
  EXPECT_EQ(expected, 5);
}

TEST(MapTest, ContainsCheck) {
  map<std::string, int> m;
  m.insert({"apple", 1});
  m.insert({"banana", 2});
  EXPECT_TRUE(m.contains("apple"));
  EXPECT_TRUE(m.contains("banana"));
  EXPECT_FALSE(m.contains("cherry"));
}

TEST(MapTest, ConstIteratorTraversal) {
  const map<int, int> m{{0, 10}, {1, 20}, {2, 30}};
  int key = 0;
  int val = 10;
  for (auto it = m.begin(); it != m.end(); ++it) {
    EXPECT_EQ((*it).first, key);
    EXPECT_EQ((*it).second, val);
    ++key;
    val += 10;
  }
}
