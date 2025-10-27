#include "s21_tests.h"

TEST(set, basic_constructor) {
  s21::set<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}
TEST(set, basic_constructor_1) {
  s21::set<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}
TEST(set, basic_constructor_2) {
  s21::set<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}

TEST(set, init_constructor) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 3U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*iter, 1);
  EXPECT_EQ(*(++iter), 2);
  EXPECT_EQ(*(++iter), 3);
}
TEST(set, init_constructor_1) {
  s21::set<int> st = {100};
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*st.begin(), 100);
}
TEST(set, init_constructor_2) {
  s21::set<int> st = {100, -100, 33, 22};
  s21::set<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 4U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*iter, -100);
  EXPECT_EQ(*(++iter), 22);
  EXPECT_EQ(*(++iter), 33);
  EXPECT_EQ(*(++iter), 100);
}

TEST(set, begin) {
  s21::set<int> st = {1, 2, 3};

  s21::set<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 1);
}

TEST(set, begin_1) {
  s21::set<int> st = {3};

  s21::set<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 3);
}

TEST(set, operator_star) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 1);
}

TEST(set, operator_increment) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  ++iter;
  int p = *iter;
  EXPECT_EQ(p, 2);
}

TEST(set, empty) {
  s21::set<int> st = {1, 2, 3};
  EXPECT_EQ(st.empty(), false);
}

TEST(set, empty_1) {
  s21::set<int> st;
  EXPECT_EQ(st.empty(), true);
}

TEST(set, size) {
  s21::set<int> st = {1, 2, 3};
  EXPECT_EQ(st.size(), 3U);
}

TEST(set, size_1) {
  s21::set<int> st;
  EXPECT_EQ(st.size(), 0U);
}

TEST(set, max_size) {
  s21::set<int> st = {1, 2, 3};
  EXPECT_EQ(st.max_size(),
            std::numeric_limits<std::size_t>::max() / sizeof(int));
}

TEST(set, clear) {
  s21::set<int> st = {1, 2, 3};
  st.clear();
  EXPECT_EQ(st.size(), 0U);
}

TEST(set, clear_1) {
  s21::set<int> st;
  st.clear();
  EXPECT_EQ(st.size(), 0U);
}

TEST(set, insert) {
  s21::set<int> st = {1, 2, 3};
  std::pair<s21::set<int>::iterator, bool> result = st.insert(5);
  s21::set<int>::iterator iter = st.begin();
  for (size_t i = 0; i < st.size() - 1; ++i) {
    ++iter;
  }
  EXPECT_EQ(st.size(), 4U);
  EXPECT_EQ(*iter, 5);
  EXPECT_EQ(result.second, true);
  int p = *result.first;
  EXPECT_EQ(p, 5);
}
TEST(set, insert_1) {
  s21::set<int> st;
  std::pair<s21::set<int>::iterator, bool> result = st.insert(5);
  s21::set<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(*iter, 5);
  EXPECT_EQ(result.second, true);
  int p = *result.first;
  EXPECT_EQ(p, 5);
}

TEST(set, insert_key) {
  s21::set<int> st = {1, 2, 3};
  std::pair<s21::set<int>::iterator, bool> result = st.insert(5);
  s21::set<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 4U);
  for (size_t i = 0; i < st.size() - 1; ++i) {
    ++iter;
  }
  EXPECT_EQ(*iter, 5);
  EXPECT_EQ(result.second, true);
}

TEST(set, insert_key_1) {
  s21::set<int> st;
  std::pair<s21::set<int>::iterator, bool> result = st.insert(5);
  s21::set<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(*iter, 5);
  EXPECT_EQ(result.second, true);
}

TEST(set, insert_key_2) {
  s21::set<int> st = {1, 2};
  s21::set<int>::iterator iter = st.begin();
  st.insert(3);
  EXPECT_EQ(st.size(), 3U);
  ++iter;
  ++iter;
  EXPECT_EQ(*(iter), 3);
}

TEST(set, erase) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(1), false);
}

TEST(set, erase_1) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  ++iter;
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(2), false);
}

TEST(set, erase_2) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int>::iterator iter = st.begin();
  ++iter;
  ++iter;
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(3), false);
}

TEST(set, swap) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int> st2 = {5, 6};

  st.swap(st2);

  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(5), 1);
  EXPECT_EQ(st.contains(6), 1);

  EXPECT_EQ(st2.size(), 3U);
  EXPECT_EQ(st2.contains(1), 1);
  EXPECT_EQ(st2.contains(2), 1);
  EXPECT_EQ(st2.contains(3), 1);
}

TEST(set, merge) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int> st2 = {5, 6};

  st.merge(st2);

  EXPECT_EQ(st.size(), 5U);
  EXPECT_EQ(st.contains(5), 1);
  EXPECT_EQ(st.contains(6), 1);
  EXPECT_EQ(st.contains(1), 1);
  EXPECT_EQ(st.contains(2), 1);
  EXPECT_EQ(st.contains(3), 1);

  EXPECT_EQ(st2.size(), 0U);
}

TEST(set, merge_2) {
  s21::set<int> st = {1, 2, 3};
  s21::set<int> st2 = {5, 6, 3};
  st.merge(st2);
  s21::set<int>::iterator iter = st.begin();
  s21::set<int>::iterator iter2 = st2.begin();

  EXPECT_EQ(st.size(), 5U);
  EXPECT_EQ(*iter, 1);
  EXPECT_EQ(*(++iter), 2);
  EXPECT_EQ(*(++iter), 3);
  EXPECT_EQ(*(++iter), 5);
  EXPECT_EQ(*(++iter), 6);

  EXPECT_EQ(st2.size(), 1U);
  EXPECT_EQ(*iter2, 3);
}

TEST(set, contains) {
  s21::set<int> st = {1, 2, 3};

  EXPECT_EQ(st.contains(1), true);
  EXPECT_EQ(st.contains(2), true);
  EXPECT_EQ(st.contains(3), true);
  EXPECT_EQ(st.contains(0), false);
}

TEST(set, insert_many) {
  s21::set<int> _set({5, 4, 1, 0, 2, 1, 4, 3, 3, 2});
  auto v = _set.insert_many(1, 90, 10);
  EXPECT_EQ(_set.contains(90), 1);
  EXPECT_EQ(_set.contains(10), 1);
  EXPECT_EQ(v[0].second, 0);
  EXPECT_EQ(v[1].second, 1);
  EXPECT_EQ(v[2].second, 1);
}

TEST(set, insert_many1) {
  s21::set<int> _set;
  auto v = _set.insert_many();
  EXPECT_EQ(v.size(), static_cast<std::size_t>(0));
  EXPECT_TRUE(_set.empty());
}

TEST(set, insert_many2) {
  s21::set<int> _set;
  auto v = _set.insert_many(5);
  EXPECT_EQ(v.size(), static_cast<std::size_t>(1));
  EXPECT_TRUE(v[0].second);
  EXPECT_EQ(*v[0].first, 5);
  EXPECT_EQ(_set.size(), static_cast<std::size_t>(1));
}

TEST(set, insert_many3) {
  s21::set<int> _set({1, 3, 5});
  auto v = _set.insert_many(7, 3, 9);
  EXPECT_EQ(_set.size(), static_cast<std::size_t>(5));
  EXPECT_TRUE(_set.contains(7));
  EXPECT_TRUE(_set.contains(9));
  EXPECT_TRUE(_set.contains(3));

  EXPECT_TRUE(v[0].second);
  EXPECT_FALSE(v[1].second);
  EXPECT_TRUE(v[2].second);
}

TEST(set, insert_many4) {
  s21::set<int> _set;
  auto v = _set.insert_many(10, 20, 30, 40, 50);
  EXPECT_EQ(_set.size(), static_cast<std::size_t>(5));

  EXPECT_TRUE(_set.contains(10));
  EXPECT_TRUE(_set.contains(20));
  EXPECT_TRUE(_set.contains(30));
  EXPECT_TRUE(_set.contains(40));
  EXPECT_TRUE(_set.contains(50));

  EXPECT_TRUE(v[0].second);
  EXPECT_TRUE(v[1].second);
  EXPECT_TRUE(v[2].second);
  EXPECT_TRUE(v[3].second);
  EXPECT_TRUE(v[4].second);
}
