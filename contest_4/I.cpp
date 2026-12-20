#include <algorithm>
#include <iostream>
#include <vector>

struct Fenwick {
  std::vector<int> tree;
  // 1-based indexing
  explicit Fenwick(int size) { tree.resize(size + 1, 0); }

  void Add(int index, int delta, int size) {
    while (index <= size) {
      tree[index] += delta;
      // jump to next
      index += (index & -index);
    }
  }

  int Sum(int index) const {
    int sum = 0;
    while (index > 0) {
      sum += tree[index];
      // jump to previous
      index -= (index & -index);
    }
    return sum;
  }
};

struct Query {
  int left;
  int right;
  int threshold;
  int id;
  int sign;
};

bool Compare(const Query& first, const Query& second) {
  return first.threshold < second.threshold;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int size;
  int query_count;
  std::cin >> size >> query_count;
  std::vector<int> positions(size + 1);
  for (int i = 1; i <= size; ++i) {
    int value;
    std::cin >> value;
    positions[value] = i;
  }

  std::vector<Query> queries;
  std::vector<int> answers(query_count, 0);
  for (int i = 0; i < query_count; ++i) {
    int left;
    int right;
    int lower_value;
    int upper_value;
    std::cin >> left >> right >> lower_value >> upper_value;
    queries.push_back({left, right, upper_value, i, 1});
    queries.push_back({left, right, lower_value - 1, i, -1});
  }
  std::sort(queries.begin(), queries.end(), Compare);

  Fenwick fenwick(size);
  int value = 1;
  for (const Query& query : queries) {
    while (value <= query.threshold) {
      fenwick.Add(positions[value], 1, size);
      ++value;
    }
    int count = fenwick.Sum(query.right) - fenwick.Sum(query.left - 1);
    answers[query.id] += query.sign * count;
  }

  for (int answer : answers) {
    std::cout << answer << '\n';
  }

  return 0;
}
