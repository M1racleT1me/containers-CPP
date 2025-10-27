#include "s21_tests.h"

TEST(List, PushBack) {
  s21::list<int> list;
  list.push_back(99);
  ASSERT_FALSE(list.empty());
  ASSERT_EQ(list.size(), static_cast<unsigned long>(1));
  EXPECT_EQ(list.back(), 99);
}

TEST(List, PushBack1) {
  s21::list<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  ASSERT_EQ(list.size(), static_cast<unsigned long>(3));
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 30);
}

TEST(List, BackThrowsOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(List, FrontThrowsOnEmptyList) {
  s21::list<int> list;
  EXPECT_THROW(list.front(), std::out_of_range);
}

TEST(List, PushBack2) {
  std::list<int> std_list;
  s21::list<int> s21_list;
  for (int i = 0; i < 5; ++i) {
    std_list.push_back(i);
    s21_list.push_back(i);
  }
  ASSERT_EQ(std_list.size(), s21_list.size());
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, PushBackComparison) {
  std::list<int> std_list;
  s21::list<int> s21_list;

  for (int i = 0; i < 5; ++i) {
    std_list.push_back(i);
    s21_list.push_back(i);
  }

  ASSERT_EQ(std_list.size(), s21_list.size());
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, SizeCheck) {
  s21::list<int> list;
  ASSERT_EQ(list.size(), static_cast<unsigned long>(0));
  list.push_back(5);
  ASSERT_EQ(list.size(), static_cast<unsigned long>(1));
  list.push_back(15);
  ASSERT_EQ(list.size(), static_cast<unsigned long>(2));
}

TEST(List, DefConstructor) {
  s21::list<int> list;
  EXPECT_TRUE(list.empty());
}

TEST(List, InitConstructor) {
  s21::list<int> list({4, 5, 6});
  EXPECT_EQ(list.size(), static_cast<unsigned long>(3));
  EXPECT_EQ(list.front(), 4);
  EXPECT_EQ(list.back(), 6);
}

TEST(List, CopyConstructor) {
  s21::list<int> original({7, 8, 9});
  s21::list<int> copy(original);
  EXPECT_EQ(copy.size(), static_cast<unsigned long>(3));
  EXPECT_EQ(copy.front(), 7);
  EXPECT_EQ(copy.back(), 9);
}

TEST(List, MoveConstructor) {
  s21::list<int> moved(s21::list<int>({10, 11, 12}));
  EXPECT_EQ(moved.size(), static_cast<unsigned long>(3));
  EXPECT_EQ(moved.front(), 10);
  EXPECT_EQ(moved.back(), 12);
}

TEST(List, IsEmpty) {
  s21::list<int> list;
  EXPECT_TRUE(list.empty());
  list.push_back(1);
  EXPECT_FALSE(list.empty());
}

TEST(List, GetSize) {
  s21::list<int> list({1, 2, 3});
  EXPECT_EQ(list.size(), static_cast<unsigned long>(3));
}

TEST(List, FrontBack) {
  s21::list<int> list({4, 5, 6});
  EXPECT_EQ(list.front(), 4);
  EXPECT_EQ(list.back(), 6);
}

TEST(List, PushFrontComparison) {
  std::list<int> std_list;
  s21::list<int> s21_list;

  for (int i = 0; i < 5; ++i) {
    std_list.push_front(i);
    s21_list.push_front(i);
  }

  ASSERT_EQ(std_list.size(), s21_list.size());
  while (!std_list.empty() && !s21_list.empty()) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, Push_PopFront) {
  s21::list<int> list;
  list.push_front(10);
  list.push_front(20);
  EXPECT_EQ(list.front(), 20);
  list.pop_front();
  EXPECT_EQ(list.front(), 10);
}

TEST(List, PopBack) {
  s21::list<int> list({1, 2, 3});
  list.pop_back();
  EXPECT_EQ(list.back(), 2);
}

TEST(List, PopBackComparison) {
  std::list<int> std_list({1, 2, 3});
  s21::list<int> s21_list({1, 2, 3});

  std_list.pop_back();
  s21_list.pop_back();

  EXPECT_EQ(std_list.size(), s21_list.size());
  EXPECT_EQ(std_list.back(), s21_list.back());
}

TEST(List, Clear) {
  s21::list<int> list({1, 2, 3});
  list.clear();
  EXPECT_TRUE(list.empty());
}

TEST(List, ClearComparison) {
  std::list<int> std_list({1, 2, 3});
  s21::list<int> s21_list({1, 2, 3});

  std_list.clear();
  s21_list.clear();

  EXPECT_TRUE(std_list.empty());
  EXPECT_TRUE(s21_list.empty());
}

TEST(List, Swap) {
  s21::list<int> list1({1, 2, 3});
  s21::list<int> list2({4, 5, 6});
  list1.swap(list2);
  EXPECT_EQ(list1.front(), 4);
  EXPECT_EQ(list2.front(), 1);
}

TEST(List, SwapComparison) {
  s21::list<int> s21_list1({1, 2, 3});
  std::list<int> std_list1({1, 2, 3});
  s21::list<int> s21_list2({4, 5, 6});
  std::list<int> std_list2({4, 5, 6});

  s21_list1.swap(s21_list2);
  std_list1.swap(std_list2);

  EXPECT_EQ(std_list1.front(), s21_list1.front());
  EXPECT_EQ(std_list2.front(), s21_list2.front());
}

TEST(List, SortComparison) {
  s21::list<int> list({3, 1, 2});
  list.sort();
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(List, Sort2) {
  std::list<int> std_list({3, 1, 2});
  s21::list<int> s21_list({3, 1, 2});

  std_list.sort();
  s21_list.sort();

  ASSERT_EQ(std_list.size(), s21_list.size());
  while (!std_list.empty() && !s21_list.empty()) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, Merge) {
  s21::list<int> list1({1, 3, 5});
  s21::list<int> list2({2, 4, 6});
  list1.merge(list2);
  EXPECT_EQ(list1.size(), static_cast<unsigned long>(6));
  list1.sort();
  EXPECT_EQ(list1.front(), 1);
  EXPECT_EQ(list1.back(), 6);
}

TEST(List, MergeComparison) {
  s21::list<int> s21_list1({1, 3, 5});
  s21::list<int> s21_list2({2, 4, 6});
  std::list<int> std_list1({1, 3, 5});
  std::list<int> std_list2({2, 4, 6});

  s21_list1.merge(s21_list2);
  std_list1.merge(std_list2);

  EXPECT_EQ(std_list1.size(), s21_list1.size());
  std_list1.sort();
  s21_list1.sort();

  EXPECT_EQ(std_list1.front(), s21_list1.front());
  EXPECT_EQ(std_list1.back(), s21_list1.back());
}

TEST(List, MergeNonEmptyListIntoEmptyList) {
  s21::list<int> list1;
  s21::list<int> list2;
  list2.push_back(4);
  list2.push_back(5);

  list1.merge(list2);  // merge non-empty list into empty list

  EXPECT_EQ(list1.size(), static_cast<unsigned long>(2));
  EXPECT_EQ(list2.size(),
            static_cast<unsigned long>(0));  // list2 should be empty
}

TEST(List, Reverse) {
  s21::list<int> list({1, 2, 3});
  list.reverse();
  EXPECT_EQ(list.front(), 3);
  EXPECT_EQ(list.back(), 1);
}

TEST(List, ReverseComparison) {
  s21::list<int> s21_list({1, 2, 3});
  std::list<int> std_list({1, 2, 3});

  s21_list.reverse();
  std_list.reverse();

  EXPECT_EQ(std_list.size(), s21_list.size());
  while (!std_list.empty() && !s21_list.empty()) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, Unique) {
  s21::list<int> list({1, 1, 2, 3, 3, 3});
  list.unique();
  EXPECT_EQ(list.size(), static_cast<unsigned long>(3));
}

TEST(List, UniqueComparison) {
  s21::list<int> s21_list({1, 1, 2, 3, 3, 3});
  std::list<int> std_list({1, 1, 2, 3, 3, 3});

  s21_list.unique();
  std_list.unique();

  EXPECT_EQ(std_list.size(), s21_list.size());
  while (!std_list.empty() && !s21_list.empty()) {
    EXPECT_EQ(std_list.front(), s21_list.front());
    std_list.pop_front();
    s21_list.pop_front();
  }
}

TEST(List, Begin) {
  s21::list<int> list({1, 2, 3});
  EXPECT_EQ(*(list.begin()), 1);
  list.reverse();
  EXPECT_EQ(*(list.begin()), 3);
}

TEST(List, End) {
  s21::list<int> list({1, 2, 3});
  EXPECT_EQ(list.end(), nullptr);
}

TEST(List, InsertManyBack) {
  s21::list<int> list;
  list.insert_many_back(1, 2, 3, 4, 5);
  EXPECT_EQ(list.size(), static_cast<unsigned long>(5));
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 5);
  int expected[] = {1, 2, 3, 4, 5};
  int index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(List, InsertManyFront) {
  s21::list<int> list;
  list.insert_many_front(1, 2, 3, 4, 5);
  EXPECT_EQ(list.size(), static_cast<unsigned long>(5));
  int expected[] = {5, 4, 3, 2, 1};
  int index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index]);
    index++;
  }
}

TEST(List, InsertManyFrontSingleElement) {
  s21::list<int> list;
  list.insert_many_front(10);
  EXPECT_EQ(list.size(), static_cast<unsigned long>(1));
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);
}

TEST(List, InsertManyFrontOrderCheck) {
  s21::list<int> list;
  list.insert_many_front(10, 20, 30);
  int expected[] = {30, 20, 10};
  int index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(ListTest, InsertManyAtBeginning) {
  s21::list<int> list;
  list.push_back(3);
  list.push_back(4);
  list.push_back(5);
  auto pos = list.begin();
  list.insert_many(pos, 1, 2);
  EXPECT_EQ(list.size(), static_cast<size_t>(5));
  std::vector<int> expected = {1, 2, 3, 4, 5};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(ListTest, InsertManyAtEnd) {
  s21::list<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  auto pos = list.end();
  list.insert_many(pos, 4, 5);
  EXPECT_EQ(list.size(), static_cast<size_t>(5));
  std::vector<int> expected = {1, 2, 3, 4, 5};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(ListTest, InsertManyInMiddle) {
  s21::list<int> list;
  list.push_back(1);
  list.push_back(4);
  list.push_back(5);
  auto pos = ++(list.begin());
  list.insert_many(pos, 2, 3);
  EXPECT_EQ(list.size(), static_cast<size_t>(5));
  std::vector<int> expected = {1, 2, 3, 4, 5};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(ListTest, InsertManyIntoEmptyList) {
  s21::list<int> list;
  list.insert_many(list.begin(), 1, 2, 3);
  EXPECT_EQ(list.size(), static_cast<size_t>(3));
  std::vector<int> expected = {1, 2, 3};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(ListTest, InsertManyEmpty) {
  s21::list<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto pos = list.end();
  list.insert_many(pos);

  EXPECT_EQ(list.size(), static_cast<size_t>(3));

  std::vector<int> expected = {1, 2, 3};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(List, InsertManyFrontEmpty) {
  s21::list<int> list;
  list.insert_many_front();
  EXPECT_EQ(list.size(), static_cast<unsigned long>(0));
  EXPECT_TRUE(list.empty());
}

TEST(List, InsertManyBackEmpty) {
  s21::list<int> list;
  list.insert_many_back();
  EXPECT_EQ(list.size(), static_cast<unsigned long>(0));
  EXPECT_TRUE(list.empty());
}

TEST(ListTest, InsertManyInMiddle5) {
  s21::list<int> list;
  list.push_back(1);
  list.push_back(7);
  auto pos = ++(list.begin());
  list.insert_many(pos, 2, 3, 4, 5, 6);
  EXPECT_EQ(list.size(), static_cast<size_t>(7));
  std::vector<int> expected = {1, 2, 3, 4, 5, 6, 7};
  size_t index = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[index++]);
  }
}

TEST(List, InsertManyBackSingleElement) {
  s21::list<int> list;
  list.insert_many_front(10);
  EXPECT_EQ(list.size(), static_cast<unsigned long>(1));
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 10);
}