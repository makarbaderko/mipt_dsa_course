#include <deque>
#include <iostream>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int query_count;
  std::cin >> query_count;

  std::deque<int> left;
  std::deque<int> right;

  for (int query = 0; query < query_count; ++query) {
    char command;
    std::cin >> command;

    if (command == '+' || command == '*') {
      int value;
      std::cin >> value;
      if (command == '+') {
        right.push_back(value);
      } else {
        right.push_front(value);
      }
    } else if (command == '-') {
      std::cout << left.front() << '\n';
      left.pop_front();
    }

    if (right.size() > left.size()) {
      // left is always no less than right
      // s.t. the middle insert is always to the right
      left.push_back(right.front());
      right.pop_front();
    }
  }

  return 0;
}
