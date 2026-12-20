#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Fenwick {
  std::vector<long long> tree;

  // 1-based indexing
  explicit Fenwick(int size) { tree.resize(size + 1, 0); }

  void Add(int index, long long delta, int size) {
    while (index <= size) {
      tree[index] += delta;
      // jump to next
      index += (index & -index);
    }
  }

  long long Sum(int index) const {
    long long sum = 0;
    while (index > 0) {
      sum += tree[index];
      // jump to previous
      index -= (index & -index);
    }
    return sum;
  }
};

struct Point {
  int x;
  int y;
  int weight;
};

struct Fenwick2D {
  std::vector<Fenwick> tree;
  std::vector<int> x_coordinates;
  std::vector<std::vector<int>> y_coordinates;
  int size;

  explicit Fenwick2D(const std::vector<Point>& points) {
    for (int i = 1; i < static_cast<int>(points.size()); ++i) {
      x_coordinates.push_back(points[i].x);
    }
    std::sort(x_coordinates.begin(), x_coordinates.end());
    x_coordinates.erase(std::unique(x_coordinates.begin(), x_coordinates.end()),
                        x_coordinates.end());

    size = static_cast<int>(x_coordinates.size());
    y_coordinates.resize(size + 1);
    for (int i = 1; i < static_cast<int>(points.size()); ++i) {
      int index =
          static_cast<int>(std::lower_bound(x_coordinates.begin(),
                                            x_coordinates.end(), points[i].x) -
                           x_coordinates.begin()) +
          1;
      while (index <= size) {
        y_coordinates[index].push_back(points[i].y);
        index += (index & -index);
      }
    }

    tree.reserve(size + 1);
    tree.emplace_back(0);
    for (int i = 1; i <= size; ++i) {
      std::sort(y_coordinates[i].begin(), y_coordinates[i].end());
      y_coordinates[i].erase(
          std::unique(y_coordinates[i].begin(), y_coordinates[i].end()),
          y_coordinates[i].end());
      tree.emplace_back(static_cast<int>(y_coordinates[i].size()));
    }
  }

  void Add(int x, int y, long long delta) {
    int index = static_cast<int>(std::lower_bound(x_coordinates.begin(),
                                                  x_coordinates.end(), x) -
                                 x_coordinates.begin()) +
                1;
    while (index <= size) {
      int position =
          static_cast<int>(std::lower_bound(y_coordinates[index].begin(),
                                            y_coordinates[index].end(), y) -
                           y_coordinates[index].begin()) +
          1;
      tree[index].Add(position, delta,
                      static_cast<int>(y_coordinates[index].size()));
      index += (index & -index);
    }
  }

  long long Sum(int x, int y) const {
    int index = static_cast<int>(
        std::upper_bound(x_coordinates.begin(), x_coordinates.end(), x) -
        x_coordinates.begin());
    long long sum = 0;
    while (index > 0) {
      int position =
          static_cast<int>(std::upper_bound(y_coordinates[index].begin(),
                                            y_coordinates[index].end(), y) -
                           y_coordinates[index].begin());
      sum += tree[index].Sum(position);
      index -= (index & -index);
    }
    return sum;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int point_count;
  std::cin >> point_count;
  std::vector<Point> points(point_count + 1);
  for (int i = 1; i <= point_count; ++i) {
    std::cin >> points[i].x >> points[i].y >> points[i].weight;
  }

  Fenwick2D fenwick(points);
  for (int i = 1; i <= point_count; ++i) {
    fenwick.Add(points[i].x, points[i].y, points[i].weight);
  }

  int query_count;
  std::cin >> query_count;
  for (int query = 0; query < query_count; ++query) {
    std::string command;
    std::cin >> command;
    if (command == "get") {
      int x;
      int y;
      std::cin >> x >> y;
      std::cout << fenwick.Sum(x, y) << '\n';
    } else {
      int index;
      int weight;
      std::cin >> index >> weight;
      fenwick.Add(points[index].x, points[index].y,
                  static_cast<long long>(weight) - points[index].weight);
      points[index].weight = weight;
    }
  }

  return 0;
}
