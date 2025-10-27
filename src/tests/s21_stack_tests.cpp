#include "s21_tests.h"

TEST(Stack, ConstructorDefault) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;
  EXPECT_EQ(s21_stack.empty(), std_stack.empty());
}

TEST(Stack, ConstructorList) {
  s21::stack<int> s21_stack = {1, 2, 3};
  std::stack<int> std_stack;
  std_stack.push(1);
  std_stack.push(2);
  std_stack.push(3);
  EXPECT_EQ(s21_stack.top(), std_stack.top());
}

TEST(Stack, ConstructorCopy) {
  s21::stack<int> s21_stack = {1, 2, 3};
  s21::stack<int> our_copy(s21_stack);
  std::stack<int> std_stack;
  std_stack.push(1);
  std_stack.push(2);
  std_stack.push(3);
  std::stack<int> std_copy(std_stack);
  EXPECT_EQ(our_copy.top(), std_copy.top());
}

TEST(Stack, ConstructorMove) {
  s21::stack<int> s21_stack = {1, 2, 3};
  s21::stack<int> our_move(std::move(s21_stack));
  std::stack<int> std_stack;
  std_stack.push(1);
  std_stack.push(2);
  std_stack.push(3);
  std::stack<int> std_move(std::move(std_stack));
  EXPECT_EQ(our_move.top(), std_move.top());
  EXPECT_EQ(s21_stack.empty(), std_stack.empty());
}

TEST(Stack, OperatorMove) {
  s21::stack<int> s21_stack_int = {1, 2, 3};
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  s21::stack<int> our_stack_empty;
  std::stack<int> std_stack_empty;
  our_stack_empty = std::move(s21_stack_int);
  std_stack_empty = std::move(std_stack_int);
  EXPECT_EQ(our_stack_empty.top(), std_stack_empty.top());
  EXPECT_EQ(s21_stack_int.empty(), std_stack_int.empty());
}

TEST(Stack, Top) {
  s21::stack<int> s21_stack_int = {1, 2, 3};
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  s21::stack<double> s21_stack_double = {1.1f, 2.1f, 3.1f};
  std::stack<double> std_stack_double;
  std_stack_double.push(1.1f);
  std_stack_double.push(2.1f);
  std_stack_double.push(3.1f);
  s21::stack<std::string> s21_stack_string = {"chi", "cago", "the", "best"};
  std::stack<std::string> std_stack_string;
  std_stack_string.push("chi");
  std_stack_string.push("cago");
  std_stack_string.push("the");
  std_stack_string.push("best");
  EXPECT_EQ(s21_stack_int.top(), std_stack_int.top());
  EXPECT_EQ(s21_stack_double.top(), std_stack_double.top());
  EXPECT_EQ(s21_stack_string.top(), std_stack_string.top());
}

TEST(Stack, Empty) {
  s21::stack<int> s21_stack_int = {1, 2, 3};
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  EXPECT_EQ(s21_stack_int.empty(), std_stack_int.empty());
  s21::stack<int> our_stack_empty;
  std::stack<int> std_stack_empty;
  EXPECT_EQ(our_stack_empty.empty(), std_stack_empty.empty());
}

TEST(Stack, Size) {
  s21::stack<int> s21_stack_int = {1, 2, 3};
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  EXPECT_EQ(s21_stack_int.size(), std_stack_int.size());
  s21::stack<int> our_stack_empty;
  std::stack<int> std_stack_empty;
  EXPECT_EQ(our_stack_empty.size(), std_stack_empty.size());
}

TEST(Stack, Push) {
  s21::stack<int> s21_stack_int;
  s21_stack_int.push(1);
  s21_stack_int.push(2);
  s21_stack_int.push(3);
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  EXPECT_EQ(s21_stack_int.top(), std_stack_int.top());
}

TEST(Stack, Pop) {
  s21::stack<int> s21_stack_int;
  s21_stack_int.push(1);
  s21_stack_int.push(2);
  s21_stack_int.push(3);
  s21_stack_int.pop();
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  std_stack_int.pop();
  EXPECT_EQ(s21_stack_int.top(), std_stack_int.top());
  s21_stack_int.pop();
  s21_stack_int.pop();
  std_stack_int.pop();
  std_stack_int.pop();
  EXPECT_EQ(s21_stack_int.empty(), std_stack_int.empty());
}

TEST(Stack, Swap) {
  s21::stack<int> s21_stack_int = {1, 2, 3};
  std::stack<int> std_stack_int;
  std_stack_int.push(1);
  std_stack_int.push(2);
  std_stack_int.push(3);
  s21::stack<int> our_stack_empty;
  std::stack<int> std_stack_empty;
  our_stack_empty.swap(s21_stack_int);
  std_stack_empty.swap(std_stack_int);
  EXPECT_EQ(our_stack_empty.top(), std_stack_empty.top());
  EXPECT_EQ(s21_stack_int.empty(), std_stack_int.empty());
}

TEST(Stack, emptyFalse) {
  s21::stack<int> res;
  res.push(3);
  EXPECT_EQ(res.empty(), false);
}

TEST(Stack, InsertManyBackZeroArgs) {
  s21::stack<int> res;
  res.insert_many_back();
  EXPECT_EQ(res.size(), static_cast<size_t>(0));
}

TEST(Stack, InsertManyBackOneArg) {
  s21::stack<int> res;
  res.insert_many_back(42);
  EXPECT_EQ(res.size(), static_cast<size_t>(1));
  EXPECT_EQ(res.top(), 42);
}

TEST(Stack, InsertManyBackThreeArgs) {
  s21::stack<int> res;
  res.insert_many_back(1, 2, 3);
  EXPECT_EQ(res.size(), static_cast<size_t>(3));
  EXPECT_EQ(res.top(), 3);
}

TEST(Stack, InsertManyBackFiveArgs) {
  s21::stack<int> res;
  res.insert_many_back(10, 20, 30, 40, 50);
  EXPECT_EQ(res.size(), static_cast<size_t>(5));
  EXPECT_EQ(res.top(), 50);
}

TEST(Stack, InsertManyBackTenArgs) {
  s21::stack<int> res;
  res.insert_many_back(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  EXPECT_EQ(res.size(), static_cast<size_t>(10));
  EXPECT_EQ(res.top(), 10);
}
