#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
  int x;
  int lower_y;
  int upper_y;
  int delta;
};

bool Compare(const Event& first, const Event& second) {
  return first.x < second.x;
}

struct SegmentTree {
  std::vector<int> covered_length;
  std::vector<int> cover_count;
  std::vector<int> coordinates;

  SegmentTree(int size, const std::vector<int>& values)
      : covered_length(4 * size, 0),
        cover_count(4 * size, 0),
        coordinates(values) {}

  void Update(int vertex, int tree_left, int tree_right, int left, int right,
              int delta) {
    if (right < tree_left || tree_right < left) {
      return;
    }
    if (left <= tree_left && tree_right <= right) {
      cover_count[vertex] += delta;
    } else {
      int middle = tree_left + (tree_right - tree_left) / 2;
      Update(vertex * 2, tree_left, middle, left, right, delta);
      Update(vertex * 2 + 1, middle + 1, tree_right, left, right, delta);
    }

    if (cover_count[vertex] > 0) {
      covered_length[vertex] =
          coordinates[tree_right] - coordinates[tree_left - 1];
    } else if (tree_left == tree_right) {
      covered_length[vertex] = 0;
    } else {
      covered_length[vertex] =
          covered_length[vertex * 2] + covered_length[vertex * 2 + 1];
    }
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int rectangle_count;
  std::cin >> rectangle_count;
  std::vector<Event> events;
  std::vector<int> coordinates;

  for (int i = 0; i < rectangle_count; ++i) {
    int left_x;
    int lower_y;
    int right_x;
    int upper_y;
    std::cin >> left_x >> lower_y >> right_x >> upper_y;
    if (left_x == right_x || lower_y == upper_y) {
      continue;
    }
    events.push_back({left_x, lower_y, upper_y, 1});
    events.push_back({right_x, lower_y, upper_y, -1});
    coordinates.push_back(lower_y);
    coordinates.push_back(upper_y);
  }

  if (events.empty()) {
    std::cout << 0 << '\n';
    return 0;
  }

  std::sort(coordinates.begin(), coordinates.end());
  coordinates.erase(std::unique(coordinates.begin(), coordinates.end()),
                    coordinates.end());
  std::sort(events.begin(), events.end(), Compare);

  int segment_count = static_cast<int>(coordinates.size()) - 1;
  SegmentTree tree(segment_count, coordinates);
  long long area = 0;
  int previous_x = events[0].x;

  for (const Event& event : events) {
    area +=
        (static_cast<long long>(event.x) - previous_x) * tree.covered_length[1];
    int left =
        static_cast<int>(std::lower_bound(coordinates.begin(),
                                          coordinates.end(), event.lower_y) -
                         coordinates.begin()) +
        1;
    int right =
        static_cast<int>(std::lower_bound(coordinates.begin(),
                                          coordinates.end(), event.upper_y) -
                         coordinates.begin());
    tree.Update(1, 1, segment_count, left, right, event.delta);
    previous_x = event.x;
  }

  std::cout << area << '\n';
  return 0;
}
