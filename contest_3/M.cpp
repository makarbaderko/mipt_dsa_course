#include <iostream>
#include <vector>

struct Node {
  int value = 0;
  int id = 0;
  int parent = 0;
  int child = 0;
  int next = 0;
  int degree = 0;
  int heap = 0;
};

struct Heap {
  std::vector<int> roots;
  int min_root = 0;
};

bool Compare(const std::vector<Node>& nodes, int first, int second) {
  if (nodes[first].value == nodes[second].value) {
    return nodes[first].id < nodes[second].id;
  }
  return nodes[first].value < nodes[second].value;
}

void SwapNodes(std::vector<Node>& nodes, std::vector<int>& positions, int first,
               int second) {
  // swap elements
  int value = nodes[first].value;
  nodes[first].value = nodes[second].value;
  nodes[second].value = value;

  // store old element indices
  int first_id = nodes[first].id;
  int second_id = nodes[second].id;
  // update element indices
  nodes[first].id = second_id;
  nodes[second].id = first_id;
  // update positions of elements
  positions[first_id] = second;
  positions[second_id] = first;
}

void LinkTrees(std::vector<Node>& nodes, int root, int child) {
  nodes[child].parent = root;
  nodes[child].next = nodes[root].child;
  nodes[root].child = child;
  ++nodes[root].degree;
}

void AddTree(std::vector<Node>& nodes, std::vector<Heap>& heaps, int heap_index,
             int root) {
  int degree = nodes[root].degree;
  while (heaps[heap_index].roots[degree] != 0) {
    int other = heaps[heap_index].roots[degree];
    heaps[heap_index].roots[degree] = 0;

    // choose smaller root
    if (Compare(nodes, other, root)) {
      int old_root = root;
      root = other;
      other = old_root;
    }

    LinkTrees(nodes, root, other);
    ++degree;
  }

  heaps[heap_index].roots[degree] = root;
  nodes[root].parent = 0;
  nodes[root].next = 0;
  nodes[root].heap = heap_index;
}

void UpdateMin(const std::vector<Node>& nodes, std::vector<Heap>& heaps,
               int heap_index) {
  heaps[heap_index].min_root = 0;
  for (int root : heaps[heap_index].roots) {
    if (root == 0) {
      continue;
    }
    if (heaps[heap_index].min_root == 0 ||
        Compare(nodes, root, heaps[heap_index].min_root)) {
      heaps[heap_index].min_root = root;
    }
  }
}

void InsertHeap(std::vector<Node>& nodes, std::vector<Heap>& heaps,
                std::vector<int>& positions, int heap_index, int value,
                int insertion_id) {
  Node node;
  node.value = value;
  node.id = insertion_id;
  nodes.push_back(node);
  positions[insertion_id] = static_cast<int>(nodes.size()) - 1;

  AddTree(nodes, heaps, heap_index, positions[insertion_id]);
  UpdateMin(nodes, heaps, heap_index);
}

void MergeHeaps(std::vector<Node>& nodes, std::vector<Heap>& heaps, int source,
                int destination) {
  if (source == destination) {
    return;
  }

  for (int& root : heaps[source].roots) {
    if (root != 0) {
      AddTree(nodes, heaps, destination, root);
      root = 0;
    }
  }

  heaps[source].min_root = 0;
  UpdateMin(nodes, heaps, destination);
}

int RemoveRoot(std::vector<Node>& nodes, std::vector<Heap>& heaps,
               std::vector<int>& positions, int root) {
  int heap_index = nodes[root].heap;
  heaps[heap_index].roots[nodes[root].degree] = 0;
  positions[nodes[root].id] = 0;

  // return children to heap
  int child = nodes[root].child;
  while (child != 0) {
    int next = nodes[child].next;
    nodes[child].parent = 0;
    nodes[child].next = 0;
    AddTree(nodes, heaps, heap_index, child);
    child = next;
  }

  nodes[root].child = 0;
  UpdateMin(nodes, heaps, heap_index);
  return heap_index;
}

int RemoveHeap(std::vector<Node>& nodes, std::vector<Heap>& heaps,
               std::vector<int>& positions, int insertion_id) {
  int index = positions[insertion_id];
  if (index == 0) {
    return 0;
  }

  // move elmt to root
  while (nodes[index].parent != 0) {
    int parent = nodes[index].parent;
    SwapNodes(nodes, positions, index, parent);
    index = parent;
  }

  return RemoveRoot(nodes, heaps, positions, index);
}

void ChangeKey(std::vector<Node>& nodes, std::vector<Heap>& heaps,
               std::vector<int>& positions, int insertion_id, int value) {
  int heap_index = RemoveHeap(nodes, heaps, positions, insertion_id);
  InsertHeap(nodes, heaps, positions, heap_index, value, insertion_id);
}

int GetMin(const std::vector<Node>& nodes, const std::vector<Heap>& heaps,
           int heap_index) {
  return nodes[heaps[heap_index].min_root].value;
}

void ExtractMin(std::vector<Node>& nodes, std::vector<Heap>& heaps,
                std::vector<int>& positions, int heap_index) {
  RemoveRoot(nodes, heaps, positions, heaps[heap_index].min_root);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int heap_count;
  int query_count;
  std::cin >> heap_count >> query_count;

  int degree_count = 1;
  for (int count = query_count; count > 0; count /= 2) {
    ++degree_count;
  }

  std::vector<Node> nodes(1);
  nodes.reserve(query_count + 1);
  std::vector<Heap> heaps(heap_count + 1);
  std::vector<int> positions(query_count + 1, 0);

  for (int i = 1; i <= heap_count; ++i) {
    heaps[i].roots.resize(degree_count, 0);
  }

  int insertion_id = 0;
  for (int query = 0; query < query_count; ++query) {
    int command;
    std::cin >> command;

    if (command == 0) {
      int heap_index;
      int value;
      std::cin >> heap_index >> value;
      ++insertion_id;
      InsertHeap(nodes, heaps, positions, heap_index, value, insertion_id);
    } else if (command == 1) {
      int source;
      int destination;
      std::cin >> source >> destination;
      MergeHeaps(nodes, heaps, source, destination);
    } else if (command == 2) {
      int index;
      std::cin >> index;
      RemoveHeap(nodes, heaps, positions, index);
    } else if (command == 3) {
      int index;
      int value;
      std::cin >> index >> value;
      ChangeKey(nodes, heaps, positions, index, value);
    } else if (command == 4) {
      int heap_index;
      std::cin >> heap_index;
      std::cout << GetMin(nodes, heaps, heap_index) << '\n';
    } else if (command == 5) {
      int heap_index;
      std::cin >> heap_index;
      ExtractMin(nodes, heaps, positions, heap_index);
    }
  }

  return 0;
}
