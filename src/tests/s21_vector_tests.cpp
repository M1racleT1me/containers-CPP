#include "s21_tests.h"

TEST(vector, Empty) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  v_s21.insert(v_s21.begin() + 1, 4);
  v_std.insert(v_std.begin() + 1, 4);
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  for (int i = 0; i < 3000; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
    EXPECT_EQ(v_s21.empty(), v_std.empty());
  }

  v_s21.erase(v_s21.begin() + 25);
  v_std.erase(v_std.begin() + 25);
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  for (int i = 0; i < 25; i++) {
    v_s21.pop_back();
    v_std.pop_back();
    EXPECT_EQ(v_s21.empty(), v_std.empty());
  }

  v_s21.clear();
  v_std.clear();
  EXPECT_EQ(v_s21.empty(), v_std.empty());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.empty(), v_std.empty());
}

TEST(vector, Size) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  EXPECT_EQ(v_s21.size(), v_std.size());

  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.size(), v_std.size());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.size(), v_std.size());

  v_s21.insert(v_s21.begin() + 1, 4);
  v_std.insert(v_std.begin() + 1, 4);
  EXPECT_EQ(v_s21.size(), v_std.size());

  for (int i = 0; i < 3000; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
    EXPECT_EQ(v_s21.size(), v_std.size());
  }

  v_s21.erase(v_s21.begin() + 25);
  v_std.erase(v_std.begin() + 25);
  EXPECT_EQ(v_s21.size(), v_std.size());

  for (int i = 0; i < 25; i++) {
    v_s21.pop_back();
    v_std.pop_back();
    EXPECT_EQ(v_s21.size(), v_std.size());
  }

  v_s21.clear();
  v_std.clear();
  EXPECT_EQ(v_s21.size(), v_std.size());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.size(), v_std.size());
}

TEST(vector, MaxSize) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
}

TEST(vector, Reserve) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  v_s21.push_back(6);
  v_std.push_back(6);
  v_s21.reserve(25);
  v_std.reserve(25);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.reserve(0);
  v_std.reserve(0);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  // v_s21.reserve(2.1);
  // v_std.reserve(2.1);

  EXPECT_THROW(v_s21.reserve(-10), std::length_error);
}

TEST(vector, Capacity) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  v_s21.push_back(6);
  v_std.push_back(6);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.insert(v_s21.begin() + 1, 4);
  v_std.insert(v_std.begin() + 1, 4);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  for (int i = 0; i < 3000; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
    EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  }

  v_s21.erase(v_s21.begin() + 25);
  v_std.erase(v_std.begin() + 25);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  for (int i = 0; i < 25; i++) {
    v_s21.pop_back();
    v_std.pop_back();
    EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  }

  v_s21.clear();
  v_std.clear();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
}

TEST(vector, ShrinkToFit) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());

  v_s21.clear();
  v_std.clear();

  v_s21.shrink_to_fit();
  v_std.shrink_to_fit();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
}

TEST(vector, Clear) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  v_s21.clear();
  v_std.clear();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());

  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  v_s21.clear();
  v_std.clear();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
}

TEST(vector, Insert) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  auto p_s21 = v_s21.insert(v_s21.begin() + 5, 5);
  auto p_std = v_std.insert(v_std.begin() + 5, 5);
  EXPECT_EQ(*p_s21, *p_std);
}

TEST(vector, Erase) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  v_s21.erase(v_s21.begin() + 5);
  v_std.erase(v_std.begin() + 5);
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
  for (auto it = v_s21.begin(); it != v_s21.end(); it++) {
    EXPECT_EQ(*it, *(v_std.begin() + (it - v_s21.begin())));
  }

  for (int i = 0; i < 5; i++) {
    v_s21.erase(v_s21.begin() + (i + 2));
    v_std.erase(v_std.begin() + (i + 2));
  }
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());

  for (auto it = v_s21.begin(); it != v_s21.end(); it++) {
    EXPECT_EQ(*it, *(v_std.begin() + (it - v_s21.begin())));
  }
}

TEST(vector, PushBack) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
  for (int i = 0; i < 5; i++) {
    v_s21.push_back(-999999999.54 + i);
    v_std.push_back(-999999999.54 + i);
  }
  for (auto it = v_s21.begin(); it != v_s21.end(); it++) {
    EXPECT_EQ(*it, *(v_std.begin() + (it - v_s21.begin())));
  }
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
}

TEST(vector, PopBack) {
  s21::vector<int> v_s21;
  std::vector<int> v_std;
  for (int i = 0; i < 15; i++) {
    v_s21.push_back(i);
    v_std.push_back(i);
  }
  v_s21.pop_back();
  v_std.pop_back();
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
  for (int i = 0; i < 5; i++) {
    v_s21.push_back(-999999999.54 + i);
    v_std.push_back(-999999999.54 + i);
    v_s21.pop_back();
    v_std.pop_back();
  }
  for (auto it = v_s21.begin(); it != v_s21.end(); it++) {
    EXPECT_EQ(*it, *(v_std.begin() + (it - v_s21.begin())));
  }
  EXPECT_EQ(v_s21.capacity(), v_std.capacity());
  EXPECT_EQ(v_s21.size(), v_std.size());
}

TEST(vector, Swap) {
  s21::vector<int> v_s21_1 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  s21::vector<int> v_s21_2 = {9, 8, 7, 6, 5, 4, 3, 2, 1};
  std::vector<int> v_std_1 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  std::vector<int> v_std_2 = {9, 8, 7, 6, 5, 4, 3, 2, 1};
  v_s21_1.swap(v_s21_2);
  v_std_1.swap(v_std_2);
  for (auto it = v_s21_1.begin(); it != v_s21_1.end(); it++) {
    EXPECT_EQ(*it, *(v_std_1.begin() + (it - v_s21_1.begin())));
  }
  for (auto it = v_s21_2.begin(); it != v_s21_2.end(); it++) {
    EXPECT_EQ(*it, *(v_std_2.begin() + (it - v_s21_2.begin())));
  }
}

TEST(VectorTest, InsertMany) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  EXPECT_EQ(vec.size(), static_cast<unsigned long>(3));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
}

TEST(VectorTest, InsertManyAtPosition) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it, 4, 5);

  EXPECT_EQ(vec.size(), static_cast<unsigned long>(5));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 4);
  EXPECT_EQ(vec[2], 5);
  EXPECT_EQ(vec[3], 2);
  EXPECT_EQ(vec[4], 3);
}

TEST(VectorTest, InsertManyAtPositionZeroArgs) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it);

  EXPECT_EQ(vec.size(), static_cast<std::size_t>(3));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
}

TEST(VectorTest, InsertManyAtPositionOneArg) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it, 4);

  EXPECT_EQ(vec.size(), static_cast<std::size_t>(4));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 4);
  EXPECT_EQ(vec[2], 2);
  EXPECT_EQ(vec[3], 3);
}

TEST(VectorTest, InsertManyAtPositionThreeArgs) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it, 4, 5, 6);

  EXPECT_EQ(vec.size(), static_cast<std::size_t>(6));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 4);
  EXPECT_EQ(vec[2], 5);
  EXPECT_EQ(vec[3], 6);
  EXPECT_EQ(vec[4], 2);
  EXPECT_EQ(vec[5], 3);
}

TEST(VectorTest, InsertManyAtPositionFiveArgs) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it, 4, 5, 6, 7, 8);

  EXPECT_EQ(vec.size(), static_cast<std::size_t>(8));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 4);
  EXPECT_EQ(vec[2], 5);
  EXPECT_EQ(vec[3], 6);
  EXPECT_EQ(vec[4], 7);
  EXPECT_EQ(vec[5], 8);
  EXPECT_EQ(vec[6], 2);
  EXPECT_EQ(vec[7], 3);
}

TEST(VectorTest, InsertManyAtPositionTenArgs) {
  s21::vector<int> vec;
  vec.insert_many_back(1, 2, 3);

  auto it = vec.begin() + 1;
  vec.insert_many(it, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13);

  EXPECT_EQ(vec.size(), static_cast<std::size_t>(13));
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 4);
  EXPECT_EQ(vec[2], 5);
  EXPECT_EQ(vec[3], 6);
  EXPECT_EQ(vec[4], 7);
  EXPECT_EQ(vec[5], 8);
  EXPECT_EQ(vec[6], 9);
  EXPECT_EQ(vec[7], 10);
  EXPECT_EQ(vec[8], 11);
  EXPECT_EQ(vec[9], 12);
  EXPECT_EQ(vec[10], 13);
  EXPECT_EQ(vec[11], 2);
  EXPECT_EQ(vec[12], 3);
}
