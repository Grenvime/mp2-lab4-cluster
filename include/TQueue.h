#ifndef __TQUEUE_H__
#define __TQUEUE_H__

const int Maxsize = 50;

template<typename T>
class TQueue
{
private:
    size_t sz;
    T* pMem;
    int head;
    int tail;
    int count;
public:
    TQueue(int size) {
        sz = size;
        head = 0;
        tail = 0;
        count = 0;

        if ((sz < 1) || (sz > Maxsize)) { throw std::exception("неправильный размер"); }
        pMem = new T[sz];
    }
    ~TQueue() {
        delete[] pMem;
    }
    TQueue(const TQueue& queue) : sz(queue.sz), head(queue.head), tail(queue.tail), count(queue.count) {
        pMem = new T[queue.sz];

        std::copy(queue.pMem, queue.pMem + sz, pMem);
    }

    TQueue(TQueue&& queue) noexcept : sz(queue.sz), head(queue.head), tail(queue.tail), count(queue.count) {
        pMem = queue.pMem;

        queue.pMem = nullptr;
        queue.sz = 0;
        queue.head = 0;
        queue.tail = 0;
        queue.count = 0;
    }

    TQueue& operator=(const TQueue& queue) {
        if (this == &queue) { return *this; }
        
        sz = queue.sz;
        head = queue.head;
        tail = queue.tail;
        count = queue.count;

        delete[] pMem;
        pMem = new T[queue.sz];
        std::copy(queue.pMem, queue.pMem + sz, pMem);

        return *this;
    }

    TQueue& operator=(TQueue&& queue) noexcept {
        if (this == &queue) { return *this; }

        sz = queue.sz;
        head = queue.head;
        tail = queue.tail;
        count = queue.count;

        delete[] pMem;
        pMem = queue.pMem;

        queue.pMem = nullptr;
        queue.sz = 0;
        queue.head = 0;
        queue.tail = 0;
        queue.count = 0;

        return *this;
    }

    bool operator==(const TQueue& queue) const {
        if (sz != queue.sz || head != queue.head || tail != queue.tail || count != queue.count) { return false; }

        for (size_t i = 0; i < sz; i++) {
            if (pMem[i] != queue.pMem[i]) { return false; }
        }

        return true;
    }
    void Push(const T& val) {
        if (count == sz) { throw std::exception("полная очередь"); }

        pMem[tail] = val;
        tail = (tail + 1) % sz;
        count++;
    }
    T Pop() {
        if (count == 0) { throw std::exception("пустая очередь"); }

        T val = pMem[head];
        head = (head + 1) % sz;
        count--;

        return val;
    }
    T Peek() const {
        if (count == 0) { throw std::exception("пустая очередь"); }

        return pMem[head];
    }
    bool is_empty() const {
        return (count == 0);
    }
    bool is_full() const {
        return (count == sz);
    }
};

#endif