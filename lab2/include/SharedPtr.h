#ifndef SHARED_PTR_H
#define SHARED_PTR_H

#include <cstddef> // Для std::size_t

template <typename T>
class SharedPtr {
public:
    SharedPtr() : ptr(nullptr), ref_count(new std::size_t(0)) {}

    explicit SharedPtr(T* p) : ptr(p), ref_count(new std::size_t(1)) {}

    SharedPtr(const SharedPtr& other) : ptr(other.ptr), ref_count(other.ref_count) {
        if (ptr) {
            ++(*ref_count);
        }
    }

    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            ref_count = other.ref_count;
            if (ptr) {
                ++(*ref_count);
            }
        }
        return *this;
    }

    SharedPtr(SharedPtr&& other) noexcept : ptr(other.ptr), ref_count(other.ref_count) {
        other.ptr = nullptr;
        other.ref_count = nullptr;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            release();
            ptr = other.ptr;
            ref_count = other.ref_count;
            other.ptr = nullptr;
            other.ref_count = nullptr;
        }
        return *this;
    }

    ~SharedPtr() {
        release();
    }

    T& operator*() const {
        return *ptr;
    }

    T* operator->() const {
        return ptr;
    }

    T* get() const {
        return ptr;
    }

    void reset(T* p = nullptr) {
        release();
        ptr = p;
        ref_count = new std::size_t(1);
    }

    std::size_t use_count() const {
        return *ref_count;
    }

private:
    void release() {
        if (ptr && --(*ref_count) == 0) {
            delete ptr;
            delete ref_count;
        }
    }

    T* ptr;
    std::size_t* ref_count;
};

#endif // SHARED_PTR_H