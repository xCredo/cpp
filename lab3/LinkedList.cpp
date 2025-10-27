#include <cassert>
#include <algorithm>
#include <iterator>
#include <vector>

template<typename T>
class LinkedList {

    
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;

        Node() : prev(this), next(this) {}
        Node(const T& v, Node* p, Node* n) : value(v), prev(p), next(n) {}
    };

    Node* sentinel;
    size_t size_;


    template<typename ValueType, typename NodePtr>
    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = ValueType;
        using difference_type = std::ptrdiff_t;
        using pointer = ValueType*;
        using reference = ValueType&;

        NodePtr node;

        Iterator(NodePtr n = nullptr) : node(n) {}

        reference operator*() const { return node->value; }
        pointer operator->() const { return &node->value; }

        Iterator& operator++() {
            node = node->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        Iterator& operator--() {
            node = node->prev;
            return *this;
        }

        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        friend bool operator==(const Iterator& a, const Iterator& b) { return a.node == b.node; }
        friend bool operator!=(const Iterator& a, const Iterator& b) { return a.node != b.node; }
    };

public:

    using iterator = Iterator<T, Node*>;
    using const_iterator = Iterator<const T, const Node*>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    LinkedList() : sentinel(new Node()), size_(0) {}

    template<typename It>
    LinkedList(It begin, It end) : LinkedList() {
        for (It it = begin; it != end; ++it)
            push_back(*it);
    }

    ~LinkedList() {
        clear();
        delete sentinel;
    }

    LinkedList(const LinkedList& other) : LinkedList() {
        for (const auto& val : other)
            push_back(val);
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            for (const auto& val : other)
                push_back(val);
        }
        return *this;
    }

    LinkedList(LinkedList&& other) noexcept 
        : sentinel(other.sentinel), size_(other.size_) {
        other.sentinel = new Node();
        other.size_ = 0;
    }

    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            delete sentinel;
            sentinel = other.sentinel;
            size_ = other.size_;
            other.sentinel = new Node();
            other.size_ = 0;
        }
        return *this;
    }


    T& front() { return sentinel->next->value; }
    const T& front() const { return sentinel->next->value; }
    T& back() { return sentinel->prev->value; }
    const T& back() const { return sentinel->prev->value; }

    void sort() {
        if (size_ < 2) return;
        
        for (size_t step = 1; step < size_; step *= 2) {
            Node* current = sentinel->next;
            Node* tail = sentinel;
            
            while (current != sentinel) {
                Node* left = current;
                Node* right = split(left, step);
                current = split(right, step);
                tail = merge(left, right, tail);
            }
        }
    }
    
    private:
    Node* split(Node* start, size_t step) {
        for (size_t i = 1; start != sentinel && i < step; ++i) {
            start = start->next;
        }
        
        if (start == sentinel) return sentinel;
        
        Node* result = start->next;
        start->next = sentinel;
        return result;
    }
    
    Node* merge(Node* left, Node* right, Node* tail) {
        Node* result = tail;
        
        while (left != sentinel && right != sentinel) {
            if (left->value <= right->value) {
                result->next = left;
                left = left->next;
            } else {
                result->next = right;
                right = right->next;
            }
            result->next->prev = result;
            result = result->next;
        }
        
        result->next = (left != sentinel) ? left : right;
        while (result->next != sentinel) {
            result->next->prev = result;
            result = result->next;
        }
        
        result->next = sentinel;
        sentinel->prev = result;
        return result;
    }

    public:

    void push_front(const T& value) {
        Node* newNode = new Node(value, sentinel, sentinel->next);
        sentinel->next->prev = newNode;
        sentinel->next = newNode;
        if (sentinel->prev == sentinel)
            sentinel->prev = newNode;
        size_++;
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value, sentinel->prev, sentinel);
        sentinel->prev->next = newNode;
        sentinel->prev = newNode;
        if (sentinel->next == sentinel)
            sentinel->next = newNode;
        size_++;
    }

    
    iterator begin() { return iterator(sentinel->next); }
    iterator end() { return iterator(sentinel); }
    const_iterator begin() const { return const_iterator(sentinel->next); }
    const_iterator end() const { return const_iterator(sentinel); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }

    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return rbegin(); }
    const_reverse_iterator crend() const { return rend(); }

    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }

    void clear() {
        Node* current = sentinel->next;
        while (current != sentinel) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        sentinel->prev = sentinel;
        sentinel->next = sentinel;
        size_ = 0;
    }
};

template<typename It>
LinkedList(It, It) -> LinkedList<typename std::iterator_traits<It>::value_type>;

int main() {
    LinkedList<int> list;
    list.push_back(1);
    list.push_front(0);
    assert(list.size() == 2);
    assert(list.front() == 0);
    assert(list.back() == 1);

    std::vector<int> vec = {2, 3, 4};
    LinkedList<int> list2(vec.begin(), vec.end());
    assert(list2.size() == 3);
    assert(*list2.begin() == 2);
    assert(*--list2.end() == 4);

    std::reverse(list2.begin(), list2.end());
    assert(list2.front() == 4);
    assert(list2.back() == 2);

    auto found = std::find(list2.begin(), list2.end(), 3);
    assert(found != list2.end() && *found == 3);

    LinkedList<int> sor;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6})
        sor.push_back(x);
    
    sor.sort();  // Используем наш метод сортировки
    
    // Проверка результата
    std::vector<int> expected = {1, 1, 2, 3, 4, 5, 6, 9};
    assert(std::equal(sor.begin(), sor.end(), expected.begin()));
}
