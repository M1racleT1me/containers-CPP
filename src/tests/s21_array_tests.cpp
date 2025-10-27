#include "s21_tests.h"

TEST(ArrayConstructorTest, DefaultConstructor) {
  s21::array<int, 10> s21_array;
  std::array<int, 10> std_array;
  ASSERT_TRUE(s21_array.size() == 10);
  ASSERT_TRUE(s21_array.size() == std_array.size());
}

TEST(ArrayConstructorTest, ZeroSizedConstructor) {
  s21::array<int, 0> s21_array;
  std::array<int, 0> std_array;
  ASSERT_TRUE(s21_array.size() == 0);
  ASSERT_TRUE(s21_array.size() == std_array.size());
}

TEST(ArrayConstructorTest, InitListConstructor) {
  s21::array<int, 3> s21_array{1, 2, 3};
  std::array<int, 3> std_array{1, 2, 3};
  ASSERT_TRUE(s21_array.size() == 3);
  ASSERT_TRUE(s21_array.size() == std_array.size());
  for (int index = 0; index < 3; index++)
    ASSERT_TRUE(s21_array[index] == std_array[index]);
}

TEST(ArrayConstructorTest, IncompleteInitList) {
  s21::array<int, 3> s21_array{1, 2};
  std::array<int, 3> std_array{1, 2};
  ASSERT_TRUE(s21_array.size() == 3);
  ASSERT_TRUE(s21_array.size() == std_array.size());
  for (int index = 0; index < 3; index++)
    ASSERT_TRUE(s21_array[index] == std_array[index]);
}

TEST(ArrayConstructorTest, AssignmentFromInitList) {
  s21::array<int, 3> s21_array = {1, 2, 3};
  std::array<int, 3> std_array = {1, 2, 3};
  ASSERT_TRUE(s21_array.size() == 3);
  ASSERT_TRUE(s21_array.size() == std_array.size());
  for (int index = 0; index < 3; index++)
    ASSERT_TRUE(s21_array[index] == std_array[index]);
}

TEST(ArrayConstructorTest, AssignmentFromIncompleteList) {
  s21::array<int, 3> s21_array = {1, 2};
  std::array<int, 3> std_array = {1, 2};
  ASSERT_TRUE(s21_array.size() == 3);
  ASSERT_TRUE(s21_array.size() == std_array.size());
  for (int index = 0; index < 3; index++)
    ASSERT_TRUE(s21_array[index] == std_array[index]);
}

TEST(ArrayConstructorTest, EmptyInitListConstructor) {
  s21::array<int, 0> s21_array{};
  std::array<int, 0> std_array{};
  ASSERT_TRUE(s21_array.size() == 0);
  ASSERT_TRUE(s21_array.size() == std_array.size());
}

TEST(ArrayConstructorTest, CopyConstructor) {
  s21::array<int, 4> original_array{1, 3, 5, 7};
  s21::array<int, 4> copied_array(original_array);
  std::array<int, 4> std_array{1, 3, 5, 7};
  std::array<int, 4> copied_std_array(std_array);
  ASSERT_TRUE(copied_array.size() == 4);
  ASSERT_TRUE(copied_array.size() == copied_std_array.size());
  for (int index = 0; index < 4; index++)
    ASSERT_TRUE(copied_array[index] == copied_std_array[index]);
}

TEST(ArrayConstructorTest, MoveConstructor) {
  s21::array<int, 4> original_array{1, 3, 5, 7};
  s21::array<int, 4> moved_array(std::move(original_array));
  std::array<int, 4> std_array{1, 3, 5, 7};
  std::array<int, 4> moved_std_array(std::move(std_array));
  ASSERT_TRUE(moved_array.size() == 4);
  ASSERT_TRUE(moved_array.size() == moved_std_array.size());
  for (int index = 0; index < 4; index++)
    ASSERT_TRUE(moved_array[index] == moved_std_array[index]);
}

TEST(ArrayConstructorTest, MoveAssignment) {
  s21::array<int, 4> original_array{1, 3, 5, 7};
  s21::array<int, 4> assigned_array = std::move(original_array);
  std::array<int, 4> std_array{1, 3, 5, 7};
  std::array<int, 4> assigned_std_array = std::move(std_array);
  ASSERT_TRUE(assigned_array.size() == 4);
  ASSERT_TRUE(assigned_array.size() == assigned_std_array.size());
  for (int index = 0; index < 4; index++)
    ASSERT_TRUE(assigned_array[index] == assigned_std_array[index]);
}

TEST(ArrayConstructorTest, PreviouslyInitializedArray) {
  s21::array<int, 4> original_array{1, 3, 5, 7};
  s21::array<int, 4> reinitialized_array = {9, 11, 13, 15};
  reinitialized_array = std::move(original_array);
  std::array<int, 4> std_array{1, 3, 5, 7};
  std::array<int, 4> reinitialized_std_array = {9, 11, 13, 15};
  reinitialized_std_array = std::move(std_array);
  ASSERT_TRUE(reinitialized_array.size() == 4);
  ASSERT_TRUE(reinitialized_array.size() == reinitialized_std_array.size());
  for (int index = 0; index < 4; index++)
    ASSERT_TRUE(reinitialized_array[index] == reinitialized_std_array[index]);
}

TEST(ArrayAccessTest, AccessAllElementsUsingAt) {
  s21::array<int, 4> s21_array{1, 3, 5, 7};
  std::array<int, 4> std_array{1, 3, 5, 7};
  for (int index = 0; index < 4; index++)
    ASSERT_TRUE(s21_array.at(index) == std_array.at(index));
}

TEST(ArrayConstructorTest, DefaultStringConstructor) {
  s21::array<std::string, 5> s21_array;
  std::array<std::string, 5> std_array;
  ASSERT_TRUE(s21_array.size() == 5);
  ASSERT_TRUE(s21_array.size() == std_array.size());
}

TEST(ArrayConstructorTest, InitStringArrayWithWords) {
  s21::array<std::string, 3> s21_array{"chicago", "the", "best"};
  std::array<std::string, 3> std_array{"chicago", "the", "best"};
  ASSERT_TRUE(s21_array.size() == 3);
  ASSERT_TRUE(s21_array.size() == std_array.size());
  for (size_t i = 0; i < 3; ++i) {
    ASSERT_TRUE(s21_array[i] == std_array[i]);
  }
  ASSERT_EQ(s21_array[0], "chicago");
  ASSERT_EQ(s21_array[1], "the");
  ASSERT_EQ(s21_array[2], "best");
}

TEST(ArrayTest, AtInvalidIndexThrowsException) {
  s21::array<int, 5> arr;

  EXPECT_THROW(arr.at(5), std::out_of_range);
  EXPECT_THROW(arr.at(6), std::out_of_range);
}

TEST(ArrayTest, MaxSize) {
  s21::array<int, 5> arr;
  EXPECT_EQ(arr.max_size(), static_cast<unsigned long>(5));
}

// Тест для метода begin
TEST(ArrayTest, Begin) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(*arr.begin(), 1);  // Проверяем, что первый элемент равен 1
}

// Тест для метода end
TEST(ArrayTest, End) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(*(arr.end() - 1), 5);  // Проверяем, что последний элемент равен 5
}

// Тест для метода swap
TEST(ArrayTest, Swap) {
  s21::array<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr2 = {5, 4, 3, 2, 1};
  arr1.swap(arr2);

  EXPECT_EQ(arr1.begin()[0], 5);  // Теперь первый элемент arr1 должен быть 5
  EXPECT_EQ(arr2.begin()[0], 1);  // Теперь первый элемент arr2 должен быть 1
}

TEST(ArrayTest, Fill) {
  s21::array<int, 5> arr;
  arr.fill(10);

  for (size_t i = 0; i < arr.max_size(); ++i) {
    EXPECT_EQ(arr.begin()[i], 10);  // Проверяем, что все элементы равны 10
  }
}