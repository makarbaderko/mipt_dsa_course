#include <iostream>
#include <vector>

const int cClearCommand = 6;

bool Compare(int first, int second, bool is_min) {
  if (is_min) {
    return first < second;
  }
  return first > second;
}

struct Heap {
  std::vector<int> values = std::vector<int>(1);
  std::vector<int> request_ids = std::vector<int>(1);
  std::vector<int> positions;
  bool is_min = true;
};

void SwapNodes(Heap& heap, int first, int second) {
  // swap elements
  int value = heap.values[first];
  heap.values[first] = heap.values[second];
  heap.values[second] = value;

  // store old request numbers
  int first_id = heap.request_ids[first];
  int second_id = heap.request_ids[second];
  // update request numbers
  heap.request_ids[first] = second_id;
  heap.request_ids[second] = first_id;
  // update positions of elements
  heap.positions[first_id] = second;
  heap.positions[second_id] = first;
}

void SiftUp(Heap& heap, int index) {
  while (index > 1) {
    int parent = index / 2;
    if (!Compare(heap.values[index], heap.values[parent], heap.is_min)) {
      break;
    }
    SwapNodes(heap, index, parent);
    index = parent;
  }
}

void SiftDown(Heap& heap, int index) {
  int size = static_cast<int>(heap.values.size()) - 1;
  while (2 * index <= size) {
    // find better child
    int child = 2 * index;
    if (child + 1 <= size &&
        Compare(heap.values[child + 1], heap.values[child], heap.is_min)) {
      ++child;
    }
    if (!Compare(heap.values[child], heap.values[index], heap.is_min)) {
      break;
    }
    SwapNodes(heap, index, child);
    index = child;
  }
}

void InsertHeap(Heap& heap, int value, int request) {
  heap.values.push_back(value);
  heap.request_ids.push_back(request);
  heap.positions[request] = static_cast<int>(heap.values.size()) - 1;
  SiftUp(heap, heap.positions[request]);
}

void RemoveHeap(Heap& heap, int index) {
  int removed_id = heap.request_ids[index];
  int last = static_cast<int>(heap.values.size()) - 1;
  // move last element to current position
  SwapNodes(heap, index, last);
  heap.values.pop_back();
  heap.request_ids.pop_back();
  heap.positions[removed_id] = 0;

  if (index == last) {
    return;
  }

  // restore order of elements
  if (index > 1 &&
      Compare(heap.values[index], heap.values[index / 2], heap.is_min)) {
    SiftUp(heap, index);
  } else {
    SiftDown(heap, index);
  }
}

void PrintTop(const Heap& heap) {
  if (heap.values.size() == 1) {
    std::cout << "error\n";
    return;
  }
  std::cout << heap.values[1] << '\n';
}

void ExtractTop(Heap& heap, Heap& other) {
  PrintTop(heap);
  if (heap.values.size() == 1) {
    return;
  }
  int request = heap.request_ids[1];
  RemoveHeap(heap, 1);
  RemoveHeap(other, other.positions[request]);
}

void ClearHeap(Heap& heap) {
  heap.values.resize(1);
  heap.request_ids.resize(1);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int query_count;
  std::cin >> query_count;

  Heap min_heap;
  Heap max_heap;
  max_heap.is_min = false;
  min_heap.positions.resize(query_count + 1, 0);
  max_heap.positions.resize(query_count + 1, 0);
  min_heap.values.reserve(query_count + 1);
  max_heap.values.reserve(query_count + 1);
  min_heap.request_ids.reserve(query_count + 1);
  max_heap.request_ids.reserve(query_count + 1);

  for (int request = 1; request <= query_count; ++request) {
    int command;
    std::cin >> command;

    if (command == 0) {
      int value;
      std::cin >> value;
      InsertHeap(min_heap, value, request);
      InsertHeap(max_heap, value, request);
      std::cout << "ok\n";
    } else if (command == 1) {
      ExtractTop(min_heap, max_heap);
    } else if (command == 2) {
      PrintTop(min_heap);
    } else if (command == 3) {
      ExtractTop(max_heap, min_heap);
    } else if (command == 4) {
      PrintTop(max_heap);
    } else if (command == 5) {
      std::cout << min_heap.values.size() - 1 << '\n';
    } else if (command == cClearCommand) {
      ClearHeap(min_heap);
      ClearHeap(max_heap);
      std::cout << "ok\n";
    }
  }

  return 0;
}
