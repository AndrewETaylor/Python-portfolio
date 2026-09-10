// =====================================================================
//  ADS103  --  Classic data structures implemented FROM SCRATCH.
//
//  Never just call the STL container -- the point of this subject is to
//  understand what's underneath. Each structure is templated and comes
//  with a small self-test in main().
//
//  Structures: DynamicArray, LinkedList (doubly), Stack, Queue,
//              HashTable (separate chaining), BST, MinHeap.
//
//  Build:  g++ -std=c++17 -O2 data_structures.cpp -o data_structures
//  Run:    ./data_structures
// =====================================================================
#include <iostream>
#include <string>
#include <stdexcept>
#include <functional>

// ---------------------------------------------------------------------
//  DynamicArray -- a growable array (like std::vector, built by hand).
// ---------------------------------------------------------------------
template <typename T>
class DynamicArray {
    T* data_;
    size_t size_;
    size_t capacity_;

    void grow() {
        size_t new_cap = capacity_ == 0 ? 4 : capacity_ * 2;
        T* new_data = new T[new_cap];
        for (size_t i = 0; i < size_; ++i) new_data[i] = data_[i];
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;
    }

public:
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}
    ~DynamicArray() { delete[] data_; }

    void push_back(const T& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = value;
    }

    void pop_back() {
        if (size_ == 0) throw std::underflow_error("pop_back on empty array");
        --size_;
    }

    T& back() {
        if (size_ == 0) throw std::out_of_range("back on empty array");
        return data_[size_ - 1];
    }

    T& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("DynamicArray index");
        return data_[index];
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
};

// ---------------------------------------------------------------------
//  LinkedList -- doubly linked, O(1) push at both ends.
// ---------------------------------------------------------------------
template <typename T>
class LinkedList {
    struct Node {
        T value;
        Node* prev;
        Node* next;
        Node(const T& v) : value(v), prev(nullptr), next(nullptr) {}
    };
    Node* head_;
    Node* tail_;
    size_t size_;

public:
    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~LinkedList() {
        while (head_) { Node* n = head_; head_ = head_->next; delete n; }
    }

    void push_back(const T& v) {
        Node* n = new Node(v);
        if (!tail_) { head_ = tail_ = n; }
        else { n->prev = tail_; tail_->next = n; tail_ = n; }
        ++size_;
    }

    void push_front(const T& v) {
        Node* n = new Node(v);
        if (!head_) { head_ = tail_ = n; }
        else { n->next = head_; head_->prev = n; head_ = n; }
        ++size_;
    }

    bool remove(const T& v) {                 // remove first match
        for (Node* cur = head_; cur; cur = cur->next) {
            if (cur->value == v) {
                if (cur->prev) cur->prev->next = cur->next; else head_ = cur->next;
                if (cur->next) cur->next->prev = cur->prev; else tail_ = cur->prev;
                delete cur; --size_; return true;
            }
        }
        return false;
    }

    void print() const {
        std::cout << "[ ";
        for (Node* cur = head_; cur; cur = cur->next) std::cout << cur->value << " ";
        std::cout << "]\n";
    }
    size_t size() const { return size_; }
};

// ---------------------------------------------------------------------
//  Stack -- LIFO, built on a singly linked chain.
// ---------------------------------------------------------------------
template <typename T>
class Stack {
    struct Node { T value; Node* next; Node(const T& v, Node* n) : value(v), next(n) {} };
    Node* top_;
    size_t size_;
public:
    Stack() : top_(nullptr), size_(0) {}
    ~Stack() { while (top_) { Node* n = top_; top_ = top_->next; delete n; } }

    void push(const T& v) { top_ = new Node(v, top_); ++size_; }
    T pop() {
        if (!top_) throw std::underflow_error("pop from empty stack");
        Node* n = top_; T v = n->value; top_ = n->next; delete n; --size_; return v;
    }
    const T& peek() const {
        if (!top_) throw std::underflow_error("peek empty stack");
        return top_->value;
    }
    bool empty() const { return size_ == 0; }
};

// ---------------------------------------------------------------------
//  Queue -- FIFO, singly linked with head + tail pointers.
// ---------------------------------------------------------------------
template <typename T>
class Queue {
    struct Node { T value; Node* next; Node(const T& v) : value(v), next(nullptr) {} };
    Node* front_;
    Node* back_;
    size_t size_;
public:
    Queue() : front_(nullptr), back_(nullptr), size_(0) {}
    ~Queue() { while (front_) { Node* n = front_; front_ = front_->next; delete n; } }

    void enqueue(const T& v) {
        Node* n = new Node(v);
        if (!back_) front_ = back_ = n;
        else { back_->next = n; back_ = n; }
        ++size_;
    }
    T dequeue() {
        if (!front_) throw std::underflow_error("dequeue from empty queue");
        Node* n = front_; T v = n->value; front_ = n->next;
        if (!front_) back_ = nullptr;
        delete n; --size_; return v;
    }
    bool empty() const { return size_ == 0; }
};

// ---------------------------------------------------------------------
//  HashTable -- string keys, separate chaining for collisions.
// ---------------------------------------------------------------------
template <typename V>
class HashTable {
    struct Entry { std::string key; V value; Entry* next;
                   Entry(const std::string& k, const V& v) : key(k), value(v), next(nullptr) {} };
    static const size_t BUCKETS = 16;
    Entry* buckets_[BUCKETS];

    size_t hash(const std::string& key) const {
        size_t h = 1469598103934665603ull;         // FNV-1a
        for (char c : key) { h ^= (size_t)c; h *= 1099511628211ull; }
        return h % BUCKETS;
    }
public:
    HashTable() { for (auto& b : buckets_) b = nullptr; }
    ~HashTable() {
        for (auto& b : buckets_)
            while (b) { Entry* e = b; b = b->next; delete e; }
    }

    void put(const std::string& key, const V& value) {
        size_t idx = hash(key);
        for (Entry* e = buckets_[idx]; e; e = e->next)
            if (e->key == key) { e->value = value; return; }   // update
        Entry* e = new Entry(key, value);
        e->next = buckets_[idx];
        buckets_[idx] = e;
    }

    bool get(const std::string& key, V& out) const {
        for (Entry* e = buckets_[hash(key)]; e; e = e->next)
            if (e->key == key) { out = e->value; return true; }
        return false;
    }
};

// ---------------------------------------------------------------------
//  BST -- binary search tree with in-order traversal.
// ---------------------------------------------------------------------
template <typename T>
class BST {
    struct Node { T value; Node* left; Node* right; Node(const T& v) : value(v), left(nullptr), right(nullptr) {} };
    Node* root_;

    Node* insert(Node* node, const T& v) {
        if (!node) return new Node(v);
        if (v < node->value) node->left = insert(node->left, v);
        else if (node->value < v) node->right = insert(node->right, v);
        return node;                                    // ignore duplicates
    }
    bool contains(Node* node, const T& v) const {
        if (!node) return false;
        if (v < node->value) return contains(node->left, v);
        if (node->value < v) return contains(node->right, v);
        return true;
    }
    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->value << " ";
        inorder(node->right);
    }
    void destroy(Node* node) { if (node) { destroy(node->left); destroy(node->right); delete node; } }
public:
    BST() : root_(nullptr) {}
    ~BST() { destroy(root_); }

    void insert(const T& v) { root_ = insert(root_, v); }
    bool contains(const T& v) const { return contains(root_, v); }
    void print_sorted() const { std::cout << "[ "; inorder(root_); std::cout << "]\n"; }
};

// ---------------------------------------------------------------------
//  MinHeap -- array-backed binary heap (basis of a priority queue).
// ---------------------------------------------------------------------
template <typename T>
class MinHeap {
    DynamicArray<T> data_;

    void swap(size_t a, size_t b) { T t = data_[a]; data_[a] = data_[b]; data_[b] = t; }

    void sift_up(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (data_[i] < data_[parent]) { swap(i, parent); i = parent; }
            else break;
        }
    }
    void sift_down(size_t i) {
        size_t n = data_.size();
        while (true) {
            size_t l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            if (l < n && data_[l] < data_[smallest]) smallest = l;
            if (r < n && data_[r] < data_[smallest]) smallest = r;
            if (smallest == i) break;
            swap(i, smallest); i = smallest;
        }
    }
public:
    void push(const T& v) { data_.push_back(v); sift_up(data_.size() - 1); }

    T pop_min() {
        if (data_.empty()) throw std::underflow_error("pop from empty heap");
        T min = data_[0];
        data_[0] = data_.back();   // move last element to the root
        data_.pop_back();          // shrink
        if (!data_.empty()) sift_down(0);
        return min;
    }
    bool empty() const { return data_.empty(); }
};

// ---------------------------------------------------------------------
//  Self-tests
// ---------------------------------------------------------------------
int main() {
    std::cout << "== DynamicArray ==\n";
    DynamicArray<int> arr;
    for (int i = 1; i <= 6; ++i) arr.push_back(i * 10);
    std::cout << "size=" << arr.size() << "  arr[3]=" << arr[3] << "\n\n";

    std::cout << "== LinkedList ==\n";
    LinkedList<int> list;
    list.push_back(2); list.push_back(3); list.push_front(1);
    list.print();
    list.remove(2);
    std::cout << "after removing 2: "; list.print();

    std::cout << "\n== Stack (LIFO) ==\n";
    Stack<std::string> st;
    st.push("a"); st.push("b"); st.push("c");
    std::cout << st.pop() << " " << st.pop() << " " << st.pop() << "\n";

    std::cout << "\n== Queue (FIFO) ==\n";
    Queue<std::string> q;
    q.enqueue("a"); q.enqueue("b"); q.enqueue("c");
    std::cout << q.dequeue() << " " << q.dequeue() << " " << q.dequeue() << "\n";

    std::cout << "\n== HashTable ==\n";
    HashTable<int> table;
    table.put("health", 100); table.put("mana", 50); table.put("health", 80);
    int v;
    if (table.get("health", v)) std::cout << "health=" << v << " (updated)\n";
    if (table.get("mana", v))   std::cout << "mana=" << v << "\n";
    std::cout << "missing key found? " << std::boolalpha << table.get("gold", v) << "\n";

    std::cout << "\n== BST (in-order = sorted) ==\n";
    BST<int> bst;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) bst.insert(x);
    bst.print_sorted();
    std::cout << "contains 40? " << bst.contains(40) << "   contains 99? " << bst.contains(99) << "\n";

    std::cout << "\n== MinHeap (priority order) ==\n";
    MinHeap<int> heap;
    for (int x : {5, 1, 8, 3, 2, 9, 4}) heap.push(x);
    std::cout << "popped in order: ";
    while (!heap.empty()) std::cout << heap.pop_min() << " ";
    std::cout << "\n";

    return 0;
}
