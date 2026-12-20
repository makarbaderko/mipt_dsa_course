#include <iostream>
#include <utility>
#include <vector>

struct SparseTable {
  std::vector<int> values;
  std::vector<int> logarithms;
  std::vector<std::vector<std::pair<int, int>>> table;

  std::pair<int, int> Merge(std::pair<int, int> left,
                            std::pair<int, int> right) const {
    int candidates[4] = {left.first, left.second, right.first, right.second};
    int first = 0;
    int second = 0;

    for (int position : candidates) {
      if (position == 0 || position == first || position == second) {
        continue;
      }
      if (first == 0 || values[position] < values[first]) {
        second = first;
        first = position;
      } else if (second == 0 || values[position] < values[second]) {
        second = position;
      }
    }

    return {first, second};
  }

  explicit SparseTable(const std::vector<int>& input) : values(input) {
    int size = static_cast<int>(values.size()) - 1;
    logarithms.resize(size + 1);
    for (int i = 2; i <= size; ++i) {
      logarithms[i] = logarithms[i / 2] + 1;
    }
    table.resize(logarithms[size] + 1,
                 std::vector<std::pair<int, int>>(size + 1));
    for (int i = 1; i <= size; ++i) {
      table[0][i] = {i, 0};
    }
    for (int level = 1; level <= logarithms[size]; ++level) {
      int length = 1 << level;
      for (int i = 1; i + length - 1 <= size; ++i) {
        table[level][i] =
            Merge(table[level - 1][i], table[level - 1][i + length / 2]);
      }
    }
  }

  int Get(int left, int right) const {
    int level = logarithms[right - left + 1];
    int length = 1 << level;
    auto answer = Merge(table[level][left], table[level][right - length + 1]);
    return values[answer.second];
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int size;
  int query_count;
  std::cin >> size >> query_count;
  std::vector<int> values(size + 1);
  for (int i = 1; i <= size; ++i) {
    std::cin >> values[i];
  }

  SparseTable sparse_table(values);
  for (int query = 0; query < query_count; ++query) {
    int left;
    int right;
    std::cin >> left >> right;
    std::cout << sparse_table.Get(left, right) << '\n';
  }

  return 0;
}
