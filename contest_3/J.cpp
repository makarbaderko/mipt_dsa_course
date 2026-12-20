#include <iostream>
#include <string>
#include <vector>

void SwapNodes(std::vector<long long>& heap, std::vector<int>& request_ids,
               std::vector<int>& positions, int first, int second) {
  // swap elements
  long long value = heap[first];
  heap[first] = heap[second];
  heap[second] = value;

  // store old request numbers
  int first_id = request_ids[first];
  int second_id = request_ids[second];
  // update request numbers
  request_ids[first] = second_id;
  request_ids[second] = first_id;
  // update positions of elements
  positions[first_id] = second;
  positions[second_id] = first;
}

void SiftUp(std::vector<long long>& heap, std::vector<int>& request_ids,
            std::vector<int>& positions, int index) {
  while (index > 1) {
    int parent = index / 2;
    if (heap[index] >= heap[parent]) {
      break;
    }
    SwapNodes(heap, request_ids, positions, index, parent);
    index = parent;
  }
}

void SiftDown(std::vector<long long>& heap, std::vector<int>& request_ids,
              std::vector<int>& positions, int index) {
  int size = static_cast<int>(heap.size()) - 1;
  while (2 * index <= size) {
    // find smaller child
    int smaller_child = 2 * index;
    if (smaller_child + 1 <= size &&
        heap[smaller_child + 1] < heap[smaller_child]) {
      ++smaller_child;
    }
    if (heap[index] <= heap[smaller_child]) {
      break;
    }
    SwapNodes(heap, request_ids, positions, index, smaller_child);
    index = smaller_child;
  }
}

void InsertHeap(std::vector<long long>& heap, std::vector<int>& request_ids,
                std::vector<int>& positions, long long value, int request) {
  heap.push_back(value);
  request_ids.push_back(request);
  positions[request] = static_cast<int>(heap.size()) - 1;
  SiftUp(heap, request_ids, positions, positions[request]);
}

long long GetMin(const std::vector<long long>& heap) { return heap[1]; }

void ExtractMin(std::vector<long long>& heap, std::vector<int>& request_ids,
                std::vector<int>& positions) {
  int removed_id = request_ids[1];
  int last = static_cast<int>(heap.size()) - 1;
  SwapNodes(heap, request_ids, positions, 1, last);
  heap.pop_back();
  request_ids.pop_back();
  positions[removed_id] = -1;

  if (heap.size() > 1) {
    SiftDown(heap, request_ids, positions, 1);
  }
}

void DecreaseKey(std::vector<long long>& heap, std::vector<int>& request_ids,
                 std::vector<int>& positions, int request, long long delta) {
  int index = positions[request];
  heap[index] -= delta;
  SiftUp(heap, request_ids, positions, index);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int query_count;
  std::cin >> query_count;

  std::vector<long long> heap(1);
  std::vector<int> request_ids(1);
  std::vector<int> positions(query_count + 1, -1);

  for (int request = 1; request <= query_count; ++request) {
    std::string command;
    std::cin >> command;

    if (command == "insert") {
      long long value;
      std::cin >> value;
      InsertHeap(heap, request_ids, positions, value, request);
    } else if (command == "getMin") {
      std::cout << GetMin(heap) << '\n';
    } else if (command == "extractMin") {
      ExtractMin(heap, request_ids, positions);
    } else if (command == "decreaseKey") {
      int insertion_request;
      long long delta;
      std::cin >> insertion_request >> delta;
      DecreaseKey(heap, request_ids, positions, insertion_request, delta);
    }
  }

  return 0;
}
