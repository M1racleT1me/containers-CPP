#include "s21_tests.h"

TEST(multiset, basic_constructor) {
  s21::multiset<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}
TEST(multiset, basic_constructor_1) {
  s21::multiset<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}
TEST(multiset, basic_constructor_2) {
  s21::multiset<int> st;
  EXPECT_EQ(st.size(), 0U);
  EXPECT_EQ(st.empty(), true);
}

TEST(multiset, init_constructor) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 3U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*iter, 1);
  EXPECT_EQ(*(++iter), 2);
  EXPECT_EQ(*(++iter), 3);
}
TEST(multiset, init_constructor_1) {
  s21::multiset<int> st = {100};
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*st.begin(), 100);
}
TEST(multiset, init_constructor_2) {
  s21::multiset<int> st = {100, -100, 33, 22};
  s21::multiset<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 4U);
  EXPECT_EQ(st.empty(), false);
  EXPECT_EQ(*iter, -100);
  EXPECT_EQ(*(++iter), 22);
  EXPECT_EQ(*(++iter), 33);
  EXPECT_EQ(*(++iter), 100);
}

TEST(multiset, begin) {
  s21::multiset<int> st = {1, 2, 3};

  s21::multiset<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 1);
}

TEST(multiset, begin_1) {
  s21::multiset<int> st = {3};

  s21::multiset<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 3);
}

TEST(multiset, operator_star) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  int p = *iter;
  EXPECT_EQ(p, 1);
}

TEST(multiset, operator_increment) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  ++iter;
  int p = *iter;
  EXPECT_EQ(p, 2);
}

TEST(multiset, empty) {
  s21::multiset<int> st = {1, 2, 3};
  EXPECT_EQ(st.empty(), false);
}

TEST(multiset, empty_1) {
  s21::multiset<int> st;
  EXPECT_EQ(st.empty(), true);
}

TEST(multiset, size) {
  s21::multiset<int> st = {1, 2, 3};
  EXPECT_EQ(st.size(), 3U);
}

TEST(multiset, size_1) {
  s21::multiset<int> st;
  EXPECT_EQ(st.size(), 0U);
}

TEST(multiset, max_size) {
  s21::multiset<int> st = {1, 2, 3};
  EXPECT_EQ(st.max_size(),
            std::numeric_limits<std::size_t>::max() / sizeof(int));
}

TEST(multiset, clear) {
  s21::multiset<int> st = {1, 2, 3};
  st.clear();
  EXPECT_EQ(st.size(), 0U);
}

TEST(multiset, clear_1) {
  s21::multiset<int> st;
  st.clear();
  EXPECT_EQ(st.size(), 0U);
}

TEST(multiset, insert) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator result = st.insert(5);
  s21::multiset<int>::iterator iter = st.begin();
  for (size_t i = 0; i < st.size() - 1; ++i) {
    ++iter;
  }
  EXPECT_EQ(st.size(), 4U);
  EXPECT_EQ(*iter, 5);
  int p = *result;
  EXPECT_EQ(p, 5);
}
TEST(multiset, insert_1) {
  s21::multiset<int> st;
  s21::multiset<int>::iterator result = st.insert(5);
  s21::multiset<int>::iterator iter = st.begin();
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(*iter, 5);
  int p = *result;
  EXPECT_EQ(p, 5);
}

TEST(multiset, insert_2) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator result = st.insert(3);
  EXPECT_EQ(st.size(), 4U);
  EXPECT_EQ(*result, 3);
}

TEST(multiset, insert_key) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator result = st.insert(3);
  EXPECT_EQ(*result, 3);
}

TEST(multiset, insert_key_1) {
  s21::multiset<int> st;
  s21::multiset<int>::iterator result = st.insert(5);
  EXPECT_EQ(st.size(), 1U);
  EXPECT_EQ(*result, 5);
}

TEST(multiset, insert_key_2) {
  s21::multiset<int> st = {1, 2};
  s21::multiset<int>::iterator result = st.insert(3);
  EXPECT_EQ(st.size(), 3U);
  EXPECT_EQ(*result, 3);
}

TEST(multiset, erase) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(1), false);
}

TEST(multiset, erase_1) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  ++iter;
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(2), false);
}

TEST(multiset, erase_2) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int>::iterator iter = st.begin();
  ++iter;
  ++iter;
  st.erase(iter);
  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(3), false);
}

TEST(multiset, erase_3) {
  s21::multiset<int> st;
  s21::multiset<int>::iterator iter = st.begin();
  EXPECT_ANY_THROW(st.erase(iter));
}

TEST(multiset, swap) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int> st2 = {5, 6};

  st.swap(st2);

  EXPECT_EQ(st.size(), 2U);
  EXPECT_EQ(st.contains(5), 1);
  EXPECT_EQ(st.contains(6), 1);

  EXPECT_EQ(st2.size(), 3U);
  EXPECT_EQ(st2.contains(1), 1);
  EXPECT_EQ(st2.contains(2), 1);
  EXPECT_EQ(st2.contains(3), 1);
}

TEST(multiset, merge) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int> st2 = {5, 6};

  st.merge(st2);

  EXPECT_EQ(st.size(), 5U);
  EXPECT_EQ(st.contains(5), 1);
  EXPECT_EQ(st.contains(6), 1);
  EXPECT_EQ(st.contains(1), 1);
  EXPECT_EQ(st.contains(2), 1);
  EXPECT_EQ(st.contains(3), 1);

  EXPECT_EQ(st2.size(), 0U);
}

TEST(multiset, merge_2) {
  s21::multiset<int> st = {1, 2, 3};
  s21::multiset<int> st2 = {5, 6, 3};
  st.merge(st2);
  s21::multiset<int>::iterator iter = st.begin();

  EXPECT_EQ(st.size(), 6U);
  EXPECT_EQ(*iter, 1);
  EXPECT_EQ(*(++iter), 2);
  EXPECT_EQ(*(++iter), 3);
  EXPECT_EQ(*(++iter), 3);
  EXPECT_EQ(*(++iter), 5);
  EXPECT_EQ(*(++iter), 6);

  EXPECT_EQ(st2.size(), 0U);
}

TEST(multiset, count) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  EXPECT_EQ(st.count(3), 3U);
}

TEST(multiset, count_1) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  EXPECT_EQ(st.count(5), 0U);
}

TEST(multiset, count_2) {
  s21::multiset<int> st = {1, 1, 1};
  EXPECT_EQ(st.count(1), 3U);
}

TEST(multiset, count_3) {
  s21::multiset<int> st;
  EXPECT_EQ(st.count(1), 0U);
}

TEST(multiset, find) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  s21::multiset<int>::iterator iter = st.find(3);
  EXPECT_EQ(*iter, 3);
}

TEST(multiset, find_1) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  s21::multiset<int>::iterator iter = st.find(2);
  EXPECT_EQ(*iter, 2);
}

TEST(multiset, find_2) {
  s21::multiset<int> st;
  EXPECT_ANY_THROW(st.find(33););
}

TEST(multiset, contains) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  EXPECT_EQ(st.contains(3), true);
}

TEST(multiset, contains_1) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  EXPECT_EQ(st.contains(2), true);
}

TEST(multiset, contains_2) { s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3}; }

TEST(multiset, contains_3) {
  s21::multiset<int> st;
  EXPECT_ANY_THROW(st.contains(0));
}

TEST(multiset, equal_range) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  std::pair<s21::multiset<int>::iterator, s21::multiset<int>::iterator> pair =
      st.equal_range(3);
  EXPECT_EQ(*pair.first, 3);
  EXPECT_EQ(*pair.second, 4);

  size_t count = 0;
  while (pair.first != pair.second) {
    ++count;
    ++pair.first;
  }
  EXPECT_EQ(count, 3U);
}

TEST(multiset, equal_range_1) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  std::pair<s21::multiset<int>::iterator, s21::multiset<int>::iterator> pair =
      st.equal_range(0);

  size_t count = 0;
  while (pair.first != pair.second) {
    ++count;
    ++pair.first;
  }
  EXPECT_EQ(count, 0U);
}

TEST(multiset, lower_bound) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  s21::multiset<int>::iterator iter = st.lower_bound(3);
  EXPECT_EQ(*iter, 3);
}

TEST(multiset, lower_bound_1) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  s21::multiset<int>::iterator iter = st.lower_bound(2);
  EXPECT_EQ(*iter, 2);
}

TEST(multiset, upper_bound) {
  s21::multiset<int> st = {1, 2, 3, 4, 3, 2, 3};
  s21::multiset<int>::iterator iter = st.upper_bound(3);
  EXPECT_EQ(*iter, 4);
}

TEST(multiset, insert_many) {
  s21::multiset<int> _multiset({5, 4, 1, 0, 2, 1, 4, 3, 3, 2});
  auto v = _multiset.insert_many(1, 90, 10);
  EXPECT_EQ(_multiset.contains(90), 1);
  EXPECT_EQ(_multiset.contains(10), 1);
  EXPECT_EQ(_multiset.count(1), static_cast<size_t>(3));
  EXPECT_EQ(v[0].second, 1);
  EXPECT_EQ(v[1].second, 1);
  EXPECT_EQ(v[2].second, 1);
}

TEST(multiset, insert_many1) {
  s21::multiset<int> _multiset;
  auto v = _multiset.insert_many();
  EXPECT_EQ(v.size(), static_cast<std::size_t>(0));
  EXPECT_TRUE(_multiset.empty());
}

TEST(multiset, insert_many2) {
  s21::multiset<int> _multiset;
  auto v = _multiset.insert_many(5);
  EXPECT_EQ(v.size(), static_cast<std::size_t>(1));
  EXPECT_EQ(*v[0].first, 5);
  EXPECT_EQ(_multiset.size(), static_cast<std::size_t>(1));
}

TEST(multiset, insert_many3) {
  s21::multiset<int> _multiset({1, 3, 5});
  auto v = _multiset.insert_many(7, 3, 9);
  EXPECT_EQ(_multiset.size(), static_cast<std::size_t>(6));
  EXPECT_EQ(*v[0].first, 7);
  EXPECT_EQ(*v[1].first, 3);
  EXPECT_EQ(*v[2].first, 9);
}

TEST(multiset, insert_many4) {
  s21::multiset<int> _multiset;
  auto v = _multiset.insert_many(10, 20, 30, 40, 50);
  EXPECT_EQ(_multiset.size(), static_cast<std::size_t>(5));
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(*v[i].first, 10 * (i + 1));
  }
}
