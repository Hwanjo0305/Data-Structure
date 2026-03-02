/* add whatever you want*/
#include "heap.h"

Heap::Heap(int capacity) {
    this->capacity = capacity;
    this->size = 0;
    this->nodes = new Node*[capacity];
}

bool Heap::empty() const {
    if(size == 0) {
        return true;
    } else {
        return false;
    }
}

void Heap::insert(int key, const std::string& value) {
    if(size >= capacity) {
        std::cerr << "Error : Heap is full." << std::endl;
    }
    Node* new_node = new Node(key, value);
    nodes[size] = new_node;
    size++;
    int current = size - 1; // index
    while(current > 0) { // except root
        int parent = (current - 1) / 2;
        if(nodes[current]->key < nodes[parent]->key) {
            std::swap(nodes[current],nodes[parent]);
            current = parent;
        } else {
            break;
        }
    }
}

void Heap::remove_min() {
    if(empty()) {
        std::cerr << "Error : No entry exists in the heap." << std::endl;
        return;
    }
    Node* min = nodes[0];
    //std::cout << min->key << std::endl;
    //std::cout << nodes[size-1]->key << std::endl;
    nodes[0] = nodes[size-1];
    nodes[size-1] = nullptr;
    delete min;
    size--;
    
    int parent = 0;
    int child1 = 1;
    int child2 = 2;

    while (child1 < size) {
        int smallest = parent;

        if (child1 < size && nodes[child1]->key < nodes[smallest]->key) {
            smallest = child1;
        }

        if (child2 < size && nodes[child2]->key < nodes[smallest]->key) {
            smallest = child2;
        }

        if (smallest != parent) {
            std::swap(nodes[parent], nodes[smallest]);
            parent = smallest;
            child1 = 2 * parent + 1;
            child2 = 2 * parent + 2;
        } else {
            break;
        }
    }
}

void Heap::replace_key(int index, int new_key) {
    if(index <= size) {
        nodes[index-1]->key = new_key;
        int parent = 0;
        int child1 = 1;
        int child2 = 2;

        while (child1 < size) {
            int smallest = parent;

            if (child1 < size && nodes[child1]->key < nodes[smallest]->key) {
                smallest = child1;
            }

            if (child2 < size && nodes[child2]->key < nodes[smallest]->key) {
                smallest = child2;
            }

            if (smallest != parent) {
                std::swap(nodes[parent], nodes[smallest]);
                parent = smallest;
                child1 = 2 * parent + 1;
                child2 = 2 * parent + 2;
            } else {
                break;
            }
        }
    } else {
        std::cerr << "Error : index is not appropriate." << std::endl;
        return;
    }
}

void Heap::print_heap() const {
    int level = 0;
    int nodes_at_level = 1;
    int count = 0;

    for (int i = 0; i < size; i++) {
        std::cout << nodes[i]->key << " ";

        count++;

        if (count == nodes_at_level) {
            std::cout << std::endl;
            count = 0;
            nodes_at_level *= 2;
        }
    }
    std::cout << std::endl;
}

Heap::~Heap() {
    for(int i = 0; i < size; i++) {
        delete nodes[i];
    }
    delete[] nodes;
}