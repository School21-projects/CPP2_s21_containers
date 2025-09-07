#include <gtest/gtest.h>

#include "../s21_containersplus.h"

TEST(multiset, test_initial_default) {
  s21::multiset<int> my_multiset;
  std::multiset<int> orig_multiset;
  EXPECT_EQ(my_multiset.empty(), orig_multiset.empty());
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
}

TEST(multiset, test_init_constructor) {
  s21::multiset<int> my_multiset{4, 1, 5, 3};
  std::multiset<int> orig_multiset{4, 1, 5, 3};
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  EXPECT_EQ(my_multiset.empty(), orig_multiset.empty());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_copy) {
  s21::multiset<int> my_multiset{6, 2};
  std::multiset<int> orig_multiset{6, 2};
  s21::multiset<int> my_copy(my_multiset);
  std::multiset<int> orig_copy(orig_multiset);
  EXPECT_EQ(my_copy.size(), orig_copy.size());
  auto my_iterator = my_copy.begin();
  auto orig_iterator = orig_copy.begin();
  bool result = true;
  for (size_t i = 0; i < my_copy.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_copy_constructor_empty) {
  s21::multiset<int> my_multiset;
  s21::multiset<int> my_copy(my_multiset);
  std::multiset<int> orig_multiset;
  std::multiset<int> orig_copy(orig_multiset);
  EXPECT_EQ(my_copy.size(), orig_copy.size());
  auto my_iterator = my_copy.begin();
  auto orig_iterator = orig_copy.begin();
  bool result = true;
  for (size_t i = 0; i < my_copy.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_move_constructor) {
  s21::multiset<int> my_multiset{1, 2, 3};
  s21::multiset<int> my_copy(my_multiset);
  s21::multiset<int> s21_move(std::move(my_multiset));
  std::multiset<int> orig_multiset{1, 2, 3};
  std::multiset<int> orig_copy(orig_multiset);
  std::multiset<int> std_move(std::move(orig_multiset));
  EXPECT_EQ(s21_move.size(), std_move.size());
  auto my_iterator = s21_move.begin();
  auto orig_iterator = std_move.begin();
  bool result = true;
  for (size_t i = 0; i < s21_move.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_move_constructor_empty) {
  s21::multiset<int> my_multiset;
  s21::multiset<int> my_copy(my_multiset);
  s21::multiset<int> s21_move(std::move(my_multiset));
  std::multiset<int> orig_multiset;
  std::multiset<int> orig_copy(orig_multiset);
  std::multiset<int> std_move(std::move(orig_multiset));
  EXPECT_EQ(s21_move.size(), std_move.size());
  auto my_iterator = s21_move.begin();
  auto orig_iterator = std_move.begin();
  bool result = true;
  for (size_t i = 0; i < s21_move.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_begin) {
  s21::multiset<int> my_multiset{5, 6, 2};
  std::multiset<int> orig_multiset{5, 6, 2};
  EXPECT_EQ(*my_multiset.begin(), *orig_multiset.begin());
}

TEST(multiset, test_end_empty) {
  s21::multiset<int> my_multiset;
  std::multiset<int> orig_multiset;
  EXPECT_EQ(*my_multiset.end(), *orig_multiset.end());
}

TEST(multiset, test_empty) {
  s21::multiset<int> my_multiset;
  std::multiset<int> orig_multiset;
  EXPECT_EQ(my_multiset.empty(), orig_multiset.empty());
}

TEST(multiset, test_not_empty) {
  s21::multiset<int> my_multiset{1, 22};
  std::multiset<int> orig_multiset{1, 22};
  EXPECT_EQ(my_multiset.empty(), orig_multiset.empty());
}

TEST(multiset, test_max_size_int) {
  s21::multiset<int> my_multiset{1};
  std::multiset<int> orig_multiset{1};
  EXPECT_EQ(my_multiset.max_size(), orig_multiset.max_size());
}

TEST(multiset, test_max_size_double) {
  s21::multiset<double> my_multiset{1.1};
  std::multiset<double> orig_multiset{1.1};
  EXPECT_EQ(my_multiset.max_size(), orig_multiset.max_size());
}

TEST(multiset, test_max_size_char) {
  s21::multiset<char> my_multiset{'a'};
  std::multiset<char> orig_multiset{'a'};
  EXPECT_EQ(my_multiset.max_size(), orig_multiset.max_size());
}

TEST(multiset, test_max_size_string) {
  s21::multiset<std::string> my_multiset{"One"};
  std::multiset<std::string> orig_multiset{"One"};
  EXPECT_EQ(my_multiset.max_size(), orig_multiset.max_size());
}

TEST(multiset, test_clear) {
  s21::multiset<int> my_multiset{1, 2, 3, 4, 5};
  std::multiset<int> orig_multiset{1, 2, 3, 4, 5};
  my_multiset.clear();
  orig_multiset.clear();
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_insert) {
  s21::multiset<int> my_multiset{1, 9999, 20000};
  my_multiset.insert(5);
  std::multiset<int> orig_multiset{1, 9999, 20000};
  orig_multiset.insert(5);
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_insert_empty) {
  s21::multiset<int> my_multiset;
  my_multiset.insert(5);
  std::multiset<int> orig_multiset;
  orig_multiset.insert(5);
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_erase_begin) {
  s21::multiset<int> my_multiset{1, 2, 3};
  my_multiset.erase(my_multiset.begin());
  std::multiset<int> orig_multiset{1, 2, 3};
  orig_multiset.erase(orig_multiset.begin());
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_erase_end) {
  s21::multiset<int> my_multiset{1, 2, 3};
  auto temp = my_multiset.end();
  --temp;
  my_multiset.erase(temp);
  std::multiset<int> orig_multiset{1, 2, 3};
  orig_multiset.erase(orig_multiset.end().operator--());
  EXPECT_EQ(my_multiset.size(), orig_multiset.size());
  auto my_iterator = my_multiset.begin();
  auto orig_iterator = orig_multiset.begin();
  bool result = true;
  for (size_t i = 0; i < my_multiset.size(); i++) {
    if (*my_iterator != *orig_iterator) {
      result = false;
      break;
    }
    my_iterator++;
    orig_iterator++;
  }
  EXPECT_TRUE(result);
}

TEST(multiset, test_insert_many) {
  s21::multiset<int> my_multiset;
  auto results = my_multiset.insert_many(1, 2, 2, 3, 4);
  EXPECT_EQ(my_multiset.size(), 5);
  EXPECT_EQ(results.size(), 5);

  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);
  EXPECT_TRUE(results[3].second);
  EXPECT_TRUE(results[4].second);
}

TEST(multiset, test_insert_many_empty) {
  s21::multiset<int> my_multiset;
  auto results = my_multiset.insert_many();

  EXPECT_EQ(my_multiset.size(), 0);
  EXPECT_EQ(results.size(), 0);
}

