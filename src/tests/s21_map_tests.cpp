#include "s21_tests.h"

TEST(map, ConstructorDefaultMap) {
  s21::map<int, char> my_empty_map;
  std::map<int, char> orig_empty_map;
  EXPECT_EQ(my_empty_map.empty(), orig_empty_map.empty());
}

TEST(map, ConstructorInitializerMap) {
  s21::map<int, char> my_map = {{1, 'x'}, {2, 'b'}, {3, 'z'}, {4, 'y'}};
  std::map<int, char> orig_map = {{1, 'x'}, {2, 'b'}, {3, 'z'}, {4, 'y'}};
  EXPECT_EQ(my_map.size(), orig_map.size());
  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, ConstructorInitializer2Map) {
  s21::map<int, char> my_map = {};
  std::map<int, char> orig_map = {};
  EXPECT_EQ(my_map.size(), orig_map.size());
  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, ConstructorCopyMap) {
  s21::map<int, int> my_map = {{1, 2}, {3, 4}, {5, 6}};
  std::map<int, int> orig_map = {{1, 2}, {3, 4}, {5, 6}};
  s21::map<int, int> my_map_copy = my_map;
  std::map<int, int> orig_map_copy = orig_map;
  EXPECT_EQ(my_map_copy.size(), orig_map_copy.size());
  auto my_it = my_map_copy.begin();
  auto orig_it = orig_map_copy.begin();
  for (; my_it != my_map_copy.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, ConstructorMoveMap) {
  s21::map<int, int> my_map = {{1, 2}, {3, 4}, {5, 6}};
  std::map<int, int> orig_map = {{1, 2}, {3, 4}, {5, 6}};
  s21::map<int, int> my_map_copy = std::move(my_map);
  std::map<int, int> orig_map_copy = std::move(orig_map);
  EXPECT_EQ(my_map.size(), orig_map.size());
  EXPECT_EQ(my_map_copy.size(), orig_map_copy.size());
  auto my_it = my_map_copy.begin();
  auto orig_it = orig_map_copy.begin();
  for (; my_it != my_map_copy.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, MapOperator) {
  s21::map<char, std::string> my_map = {
      {'a', "Alina"}, {'b', "Boris"}, {'c', "Chuck"}};
  std::map<char, std::string> orig_map = {
      {'a', "Alina"}, {'b', "Boris"}, {'c', "Chuck"}};
  my_map['a'] = "Alisa";
  orig_map['a'] = "Alisa";
  orig_map['b'] = "Ben";
  EXPECT_TRUE(my_map['a'] == orig_map['a']);
  EXPECT_FALSE(my_map['b'] == orig_map['b']);
  EXPECT_TRUE(my_map['c'] == orig_map['c']);
}

TEST(map, MapAtOperatorException) {
  s21::map<char, std::string> my_map = {
      {'a', "Alina"}, {'b', "Boris"}, {'c', "Chuck"}};
  EXPECT_THROW(my_map.at('g') = "Alisa", std::out_of_range);
}

TEST(map, MapAtOperator) {
  s21::map<char, std::string> my_map = {
      {'a', "Alina"}, {'b', "Boris"}, {'c', "Chuck"}};
  std::map<char, std::string> orig_map = {
      {'a', "Alina"}, {'b', "Boris"}, {'c', "Chuck"}};
  my_map.at('a') = "Alisa";
  orig_map.at('a') = "Alisa";
  orig_map.at('b') = "Ben";
  EXPECT_TRUE(my_map['a'] == orig_map['a']);
  EXPECT_FALSE(my_map['b'] == orig_map['b']);
  EXPECT_TRUE(my_map['c'] == orig_map['c']);
}

TEST(map, MapCapacity) {
  s21::map<char, std::string> my_map;
  std::map<char, std::string> orig_map;
  EXPECT_TRUE(my_map.empty() == orig_map.empty());
  my_map.insert('z', "wow");
  EXPECT_FALSE(my_map.empty() == orig_map.empty());
  EXPECT_EQ(my_map.size(), static_cast<size_t>(1));
}

TEST(map, MapClear) {
  s21::map<int, int> my_map;
  std::map<int, int> orig_map;
  my_map.clear();
  orig_map.clear();
  EXPECT_EQ(my_map.empty(), orig_map.empty());
  my_map.insert(std::make_pair(1, 1));
  orig_map.insert(std::make_pair(1, 1));
  EXPECT_EQ(my_map.empty(), orig_map.empty());
  my_map.clear();
  orig_map.clear();
  EXPECT_EQ(my_map.empty(), orig_map.empty());
}

TEST(map, MapInsert1) {
  s21::map<int, char> my_map;
  std::map<int, char> orig_map;
  my_map.insert(std::make_pair(1, 'a'));
  my_map.insert(std::make_pair(2, 'a'));
  my_map.insert(std::make_pair(3, 'a'));
  orig_map.insert(std::make_pair(1, 'a'));
  orig_map.insert(std::make_pair(2, 'a'));
  orig_map.insert(std::make_pair(3, 'a'));

  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }

  auto pr1 = my_map.insert(std::make_pair(1, 'a'));
  auto pr2 = orig_map.insert(std::make_pair(1, 'a'));
  EXPECT_TRUE(pr1.second == pr2.second);
}

TEST(map, MapInsert2) {
  s21::map<int, char> my_map;
  std::map<int, char> orig_map;
  my_map.insert(1, 'a');
  my_map.insert(2, 'a');
  my_map.insert(3, 'a');
  orig_map.insert(std::make_pair(1, 'a'));
  orig_map.insert(std::make_pair(2, 'a'));
  orig_map.insert(std::make_pair(3, 'a'));

  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }

  auto pr1 = my_map.insert(1, 'a');
  auto pr2 = orig_map.insert(std::make_pair(1, 'a'));
  EXPECT_TRUE(pr1.second == pr2.second);
}

TEST(map, MapInsert3) {
  s21::map<int, char> my_map;
  std::map<int, char> orig_map;
  my_map.insert(1, 'a');
  my_map.insert(2, 'a');
  my_map.insert(3, 'a');
  orig_map.insert(std::make_pair(1, 'a'));
  orig_map.insert(std::make_pair(2, 'a'));
  orig_map.insert(std::make_pair(3, 'a'));

  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }

  auto pr1 = my_map.insert_or_assign(1, 'b');
  auto i = orig_map.begin();
  EXPECT_TRUE((*pr1.first).first == (*i).first);
  EXPECT_FALSE((*pr1.first).second == (*i).second);
}

TEST(map, MapInsert4) {
  s21::map<int, int> _map(
      {std::pair<int, int>{5, 4}, {1, 0}, {2, 1}, {4, 3}, {3, 2}});
  _map.insert_or_assign(5, 9);
  EXPECT_EQ(_map[5], 9);
}

TEST(map, MapErase) {
  s21::map<int, int> _map(
      {std::pair<int, int>{5, 4}, {1, 0}, {2, 1}, {4, 3}, {3, 2}});
  auto i = _map.insert_or_assign(5, 4).first;
  _map.erase(i);
  EXPECT_THROW(_map.at(5), std::out_of_range);
}

TEST(map, InsertNewKey) {
  s21::map<int, int> _map;
  auto pr1 = _map.insert_or_assign(10, 100);
  EXPECT_TRUE(pr1.second);
  EXPECT_EQ(_map[10], 100);
}

TEST(map, MapErase1) {
  s21::map<int, int> _map;
  auto i = _map.insert(5, 9).first;
  _map.erase(i);
  EXPECT_THROW(_map.at(5), std::out_of_range);
}

TEST(map, MapErase2) {
  s21::map<int, int> _map(
      {std::pair<int, int>{5, 4}, {1, 0}, {2, 1}, {4, 3}, {3, 2}});
  auto i = _map.insert_or_assign(1, 9).first;
  _map.erase(i);
  EXPECT_THROW(_map.at(1), std::out_of_range);
}

TEST(map, MapErase3) {
  s21::map<int, char> my_map = {{1, 'x'}, {2, 'b'}, {3, 'z'}, {4, 'y'}};
  std::map<int, char> orig_map = {{1, 'x'}, {2, 'b'}, {3, 'z'}, {4, 'y'}};
  EXPECT_EQ(my_map.size(), orig_map.size());
  my_map.erase(my_map.begin());
  orig_map.erase(orig_map.begin());
  EXPECT_EQ(my_map.size(), orig_map.size());
  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, SwapMap) {
  s21::map<int, int> my_map = {{1, 1}};
  s21::map<int, int> my_swap_map = {{3, 3}, {4, 4}};

  my_map.swap(my_swap_map);
  EXPECT_EQ(my_map.size(), static_cast<size_t>(2));
  EXPECT_EQ(my_swap_map.size(), static_cast<size_t>(1));
  auto x = (*(my_map.begin())).first;
  auto y = (*(my_swap_map.begin())).first;
  EXPECT_EQ(x, 3);
  EXPECT_EQ(y, 1);
}

TEST(map, MergeMap) {
  s21::map<int, int> my_map = {{1, 1}, {4, 4}, {2, 2}};
  s21::map<int, int> my_map_merge = {{3, 3}, {4, 4}};

  std::map<int, int> orig_map = {{1, 1}, {4, 4}, {2, 2}};
  std::map<int, int> orig_map_merge = {{3, 3}, {4, 4}};

  my_map.merge(my_map_merge);
  orig_map.merge(orig_map_merge);

  auto my_it = my_map.begin();
  auto orig_it = orig_map.begin();
  for (; my_it != my_map.end(); ++my_it, ++orig_it) {
    EXPECT_TRUE((*my_it).first == (*orig_it).first);
    EXPECT_TRUE((*my_it).second == (*orig_it).second);
  }
}

TEST(map, insert_many) {
  s21::map<int, int> _map(
      {std::pair<int, int>{15, 4}, {1, 0}, {2, 1}, {4, 3}, {3, 2}});
  auto v =
      _map.insert_many(std::pair<int, int>{5, 9}, std::pair<int, int>{2, 9},
                       std::pair<int, int>{7, 3});
  EXPECT_EQ(_map[5], 9);
  EXPECT_EQ(_map[7], 3);
  EXPECT_EQ(_map[2], 1);
  EXPECT_EQ(v[0].second, 1);
  EXPECT_EQ(v[1].second, 0);
  EXPECT_EQ(v[2].second, 1);
}

TEST(map, insert_many1) {
  s21::map<int, std::string> _map(
      {std::pair<int, std::string>{1, "one"}, {2, "two"}, {3, "three"}});
  auto v = _map.insert_many(std::pair<int, std::string>{4, "four"},
                            std::pair<int, std::string>{5, "five"},
                            std::pair<int, std::string>{6, "six"});
  EXPECT_EQ(_map[4], "four");
  EXPECT_EQ(_map[5], "five");
  EXPECT_EQ(_map[6], "six");
  EXPECT_TRUE(v[0].second);
  EXPECT_TRUE(v[1].second);
  EXPECT_TRUE(v[2].second);
}

TEST(map, insert_many2) {
  s21::map<int, int> _map({{10, 100}, {20, 200}, {30, 300}});
  auto v = _map.insert_many(std::pair<int, int>{10, 999},
                            std::pair<int, int>{20, 888});
  EXPECT_EQ(_map[10], 100);
  EXPECT_EQ(_map[20], 200);
  EXPECT_FALSE(v[0].second);
  EXPECT_FALSE(v[1].second);
}

TEST(map, insert_many3) {
  s21::map<int, int> _map({{1, 10}, {2, 20}});
  auto v =
      _map.insert_many(std::pair<int, int>{1, 999}, std::pair<int, int>{3, 30},
                       std::pair<int, int>{4, 40});
  EXPECT_EQ(_map[1], 10);
  EXPECT_EQ(_map[3], 30);
  EXPECT_EQ(_map[4], 40);
  EXPECT_FALSE(v[0].second);
  EXPECT_TRUE(v[1].second);
  EXPECT_TRUE(v[2].second);
}

TEST(map, insert_many4) {
  s21::map<int, int> _map;
  auto v = _map.insert_many(std::pair<int, int>{1, 100},
                            std::pair<int, int>{2, 200});
  EXPECT_EQ(_map[1], 100);
  EXPECT_EQ(_map[2], 200);
  EXPECT_TRUE(v[0].second);
  EXPECT_TRUE(v[1].second);
}

TEST(map, insert_many5) {
  s21::map<int, int> _map({{1, 10}});
  auto v = _map.insert_many();
  EXPECT_EQ(_map.size(), static_cast<std::size_t>(1));
  EXPECT_TRUE(v.empty());
}
