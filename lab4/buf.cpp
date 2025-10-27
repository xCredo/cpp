#include <iostream>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <random>
#include <chrono>
#include <atomic>

template <typename T>
class CircularBuffer {
public:
    explicit CircularBuffer(size_t capacity) 
        : buffer_(capacity), capacity_(capacity), size_(0), head_(0), tail_(0) {}

    void push(T item) {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock, [this]() { return size_ < capacity_; });
        
        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % capacity_;
        ++size_;
        
        not_empty_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [this]() { return size_ > 0; });
        
        T item = buffer_[head_];
        head_ = (head_ + 1) % capacity_;
        --size_;
        
        not_full_.notify_one();
        return item;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return size_;
    }

private:
    std::vector<T> buffer_;
    size_t capacity_;
    size_t size_;
    size_t head_;
    size_t tail_;
    
    mutable std::mutex mutex_;
    std::condition_variable not_full_;
    std::condition_variable not_empty_;
};

void publisher_thread(CircularBuffer<int>& buffer, double mean, double stddev, std::atomic<bool>& running) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> dist(mean, stddev);

    while (running) {
        int n = static_cast<int>(dist(gen));
        if (n < 0) n = 0;
        
        buffer.push(n);
        std::this_thread::sleep_for(std::chrono::milliseconds(n));
    }
}

void subscriber_thread(CircularBuffer<int>& buffer, double mean, double stddev, std::atomic<bool>& running) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> dist(mean, stddev);

    while (running) {
        int s = static_cast<int>(dist(gen));
        if (s < 0) s = 0;
        
        int n = buffer.pop();
        std::cout << "Popped: " << n << " (Buffer size: " << buffer.size() << ")" << std::endl;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(s));
    }
}

int main(int argc, char* argv[]) {
    if (argc != 6) {
        std::cerr << "Usage: " << argv[0] << " <buf_cap> <pub_mean> <pub_stddev> <sub_mean> <sub_stddev>" << std::endl;
        return 1;
    }

    int buf_cap = std::stoi(argv[1]);
    double pub_mean = std::stod(argv[2]);
    double pub_stddev = std::stod(argv[3]);
    double sub_mean = std::stod(argv[4]);
    double sub_stddev = std::stod(argv[5]);

    CircularBuffer<int> buffer(buf_cap);
    std::atomic<bool> running(true);

    std::thread publisher(publisher_thread, std::ref(buffer), pub_mean, pub_stddev, std::ref(running));
    std::thread subscriber(subscriber_thread, std::ref(buffer), sub_mean, sub_stddev, std::ref(running));

    // Дадим потокам поработать 10 секунд
    std::this_thread::sleep_for(std::chrono::seconds(10));
    
    running = false;
    publisher.join();
    subscriber.join();

    return 0;
}
