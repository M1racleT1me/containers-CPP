#include "s21_tests.h"

TEST(Queue, Constructor_Default) {
  s21::queue<int> s21_queue;
  std::queue<int> std_queue;
  EXPECT_EQ(s21_queue.empty(), std_queue.empty());
}

TEST(Queue, Constructor_List) {
  s21::queue<int> s21_queue = {1, 2, 3};
  std::queue<int> std_queue;
  std_queue.push(1);
  std_queue.push(2);
  std_queue.push(3);
  EXPECT_EQ(s21_queue.front(), std_queue.front());
  EXPECT_EQ(s21_queue.back(), std_queue.back());
}

TEST(Queue, Constructor_Copy) {
  s21::queue<int> s21_queue = {1, 2, 3};
  s21::queue<int> our_copy(s21_queue);
  std::queue<int> std_queue;
  std_queue.push(1);
  std_queue.push(2);
  std_queue.push(3);
  std::queue<int> std_copy(std_queue);
  EXPECT_EQ(our_copy.front(), std_copy.front());
  EXPECT_EQ(our_copy.back(), std_copy.back());
}

TEST(Queue, Constructor_Move) {
  s21::queue<int> s21_queue = {1, 2, 3};
  s21::queue<int> our_copy(s21_queue);

  std::queue<int> std_queue;
  std_queue.push(1);
  std_queue.push(2);
  std_queue.push(3);
  std::queue<int> std_copy(std_queue);

  EXPECT_EQ(our_copy.front(), std_copy.front());
  EXPECT_EQ(our_copy.back(), std_copy.back());
  EXPECT_EQ(our_copy.empty(), std_copy.empty());
  EXPECT_EQ(our_copy.size(), std_copy.size());

  EXPECT_EQ(s21_queue.front(), std_queue.front());
  EXPECT_EQ(s21_queue.back(), std_queue.back());
  EXPECT_EQ(s21_queue.empty(), std_queue.empty());
  EXPECT_EQ(s21_queue.size(), std_queue.size());
}
TEST(Queue, Operator_Move) {
  s21::queue<int> s21_queue_int = {1, 2, 3};
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  s21::queue<int> s21_queue_empty;
  std::queue<int> std_queue_empty;
  s21_queue_empty = std::move(s21_queue_int);
  std_queue_empty = std::move(std_queue_int);
  EXPECT_EQ(s21_queue_empty.front(), std_queue_empty.front());
  EXPECT_EQ(s21_queue_empty.back(), std_queue_empty.back());
  EXPECT_EQ(s21_queue_int.empty(), std_queue_int.empty());
}

TEST(Queue, FrontAndBack) {
  s21::queue<int> s21_queue_int = {1, 2, 3};
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  s21::queue<double> our_queue_double = {1.1f, 2.1f, 3.1f};
  std::queue<double> std_queue_double;
  std_queue_double.push(1.1f);
  std_queue_double.push(2.1f);
  std_queue_double.push(3.1f);
  s21::queue<std::string> our_queue_string = {"abc", "def", "ghf"};
  std::queue<std::string> std_queue_string;
  std_queue_string.push("abc");
  std_queue_string.push("def");
  std_queue_string.push("ghf");
  EXPECT_EQ(s21_queue_int.front(), std_queue_int.front());
  EXPECT_EQ(our_queue_double.front(), std_queue_double.front());
  EXPECT_EQ(our_queue_string.front(), std_queue_string.front());
  EXPECT_EQ(s21_queue_int.back(), std_queue_int.back());
  EXPECT_EQ(our_queue_double.back(), std_queue_double.back());
  EXPECT_EQ(our_queue_string.back(), std_queue_string.back());
}

TEST(Queue, Empty) {
  s21::queue<int> s21_queue_int = {1, 2, 3};
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  EXPECT_EQ(s21_queue_int.empty(), std_queue_int.empty());
  s21::queue<int> s21_queue_empty;
  std::queue<int> std_queue_empty;
  EXPECT_EQ(s21_queue_empty.empty(), std_queue_empty.empty());
}

TEST(Queue, Size) {
  s21::queue<int> s21_queue_int = {1, 2, 3};
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  EXPECT_EQ(s21_queue_int.size(), std_queue_int.size());
  s21::queue<int> s21_queue_empty;
  std::queue<int> std_queue_empty;
  EXPECT_EQ(s21_queue_empty.size(), std_queue_empty.size());
}

TEST(Queue, Push) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.push(1);
  s21_queue_int.push(2);
  s21_queue_int.push(3);
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  EXPECT_EQ(s21_queue_int.front(), std_queue_int.front());
  EXPECT_EQ(s21_queue_int.back(), std_queue_int.back());
}

TEST(Queue, Pop) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.push(1);
  s21_queue_int.push(2);
  s21_queue_int.push(3);
  s21_queue_int.pop();
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  std_queue_int.pop();
  EXPECT_EQ(s21_queue_int.front(), std_queue_int.front());
  EXPECT_EQ(s21_queue_int.back(), std_queue_int.back());
  s21_queue_int.pop();
  s21_queue_int.pop();
  std_queue_int.pop();
  std_queue_int.pop();
  EXPECT_EQ(s21_queue_int.empty(), std_queue_int.empty());
}

TEST(Queue, Swap) {
  s21::queue<int> s21_queue_int = {1, 2, 3};
  std::queue<int> std_queue_int;
  std_queue_int.push(1);
  std_queue_int.push(2);
  std_queue_int.push(3);
  s21::queue<int> s21_queue_empty;
  std::queue<int> std_queue_empty;
  s21_queue_empty.swap(s21_queue_int);
  std_queue_empty.swap(std_queue_int);
  EXPECT_EQ(s21_queue_empty.front(), std_queue_empty.front());
  EXPECT_EQ(s21_queue_empty.back(), std_queue_empty.back());
  EXPECT_EQ(s21_queue_int.empty(), std_queue_int.empty());
}

// Тестирование метода push
TEST(Queue, Push2) {
  s21::queue<int> s21_queue;
  std::queue<int> std_queue;

  s21_queue.push(10);
  std_queue.push(10);

  s21_queue.push(20);
  std_queue.push(20);

  EXPECT_EQ(s21_queue.front(), std_queue.front());
  EXPECT_EQ(s21_queue.back(), std_queue.back());

  s21_queue.push(30);
  std_queue.push(30);

  EXPECT_EQ(s21_queue.back(), std_queue.back());
}

TEST(Queue, Front) {
  s21::queue<int> s21_queue;
  std::queue<int> std_queue;

  s21_queue.push(1);
  std_queue.push(1);

  EXPECT_EQ(s21_queue.front(), std_queue.front());

  s21_queue.push(2);
  std_queue.push(2);

  EXPECT_EQ(s21_queue.front(), std_queue.front());
}

TEST(Queue, Back) {
  s21::queue<int> s21_queue;
  std::queue<int> std_queue;

  s21_queue.push(1);
  std_queue.push(1);

  EXPECT_EQ(s21_queue.back(), std_queue.back());

  s21_queue.push(5);
  std_queue.push(5);

  EXPECT_EQ(s21_queue.back(), std_queue.back());
}

TEST(Queue, Empty2) {
  s21::queue<int> s21_queue;
  std::queue<int> std_queue;

  EXPECT_EQ(s21_queue.empty(), std_queue.empty());

  s21_queue.push(1);
  std_queue.push(1);

  EXPECT_EQ(s21_queue.empty(), std_queue.empty());

  s21_queue.pop();
  std_queue.pop();

  EXPECT_EQ(s21_queue.empty(), std_queue.empty());
}

TEST(Queue, PushSingleElement) {
  s21::queue<int> s21_queue;
  s21_queue.push(42);
  EXPECT_EQ(s21_queue.front(), 42);
  EXPECT_EQ(s21_queue.back(), 42);
}

TEST(Queue, PushMultipleElements) {
  s21::queue<int> s21_queue;
  s21_queue.push(5);
  EXPECT_EQ(s21_queue.front(), 5);
  EXPECT_EQ(s21_queue.back(), 5);

  s21_queue.push(10);
  EXPECT_EQ(s21_queue.front(), 5);
  EXPECT_EQ(s21_queue.back(), 10);

  s21_queue.push(15);
  EXPECT_EQ(s21_queue.front(), 5);
  EXPECT_EQ(s21_queue.back(), 15);
}

TEST(Queue, InitializationWithInitializerList) {
  s21::queue<int> s21_queue = {1, 2, 3};

  EXPECT_EQ(s21_queue.front(), 1);
  EXPECT_EQ(s21_queue.back(), 3);

  s21_queue.pop();
  EXPECT_EQ(s21_queue.front(), 2);

  s21_queue.pop();
  EXPECT_EQ(s21_queue.front(), 3);

  s21_queue.pop();
  EXPECT_TRUE(s21_queue.empty());
}

TEST(Queue, SwapAndPop) {
  s21::queue<int> queue1 = {1, 2, 3};
  s21::queue<int> queue2 = {4, 5};

  queue1.swap(queue2);

  EXPECT_EQ(queue1.front(), 4);
  EXPECT_EQ(queue1.back(), 5);
  EXPECT_EQ(queue2.front(), 1);
  EXPECT_EQ(queue2.back(), 3);

  queue1.pop();
  queue2.pop();

  EXPECT_EQ(queue1.front(), 5);
  EXPECT_EQ(queue1.back(), 5);
  EXPECT_EQ(queue2.front(), 2);
  EXPECT_EQ(queue2.back(), 3);
}

TEST(Queue, InsertManyBackZeroArgs) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.insert_many_back();
  EXPECT_TRUE(s21_queue_int.empty());
}

TEST(Queue, InsertManyBackOneArg) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.insert_many_back(42);
  EXPECT_EQ(s21_queue_int.front(), 42);
  EXPECT_EQ(s21_queue_int.back(), 42);
  EXPECT_EQ(s21_queue_int.size(), static_cast<std::size_t>(1));
}

TEST(Queue, InsertManyBackThreeArg) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.insert_many_back(1, 2, 3);
  EXPECT_EQ(s21_queue_int.front(), 1);
  EXPECT_EQ(s21_queue_int.back(), 3);
}

TEST(Queue, InsertManyBackFiveArgs) {
  s21::queue<int> s21_queue_int;
  s21_queue_int.insert_many_back(1, 2, 3, 4, 5);
  EXPECT_EQ(s21_queue_int.front(), 1);
  EXPECT_EQ(s21_queue_int.back(), 5);
  EXPECT_EQ(s21_queue_int.size(), static_cast<std::size_t>(5));
}
