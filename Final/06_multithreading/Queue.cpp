#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

//(1) Basic Queue
//Not thread safe
template <class T>
class queue{
    std::queue<T> _queue;
    public:
        queue(){}
        void push(T value){
            _queue.push(value);
        }
        T pop(){
            T res = _queue.front();
            _queue.pop();
            return res;
        }
};

//Thread-safe Queue
//Safe becuase it locks the queue every time it modifies(push, pop)
//Inefficient since locking sequence is expensive in terms of time
template <class T>
class thread_safe_queue{
    std::queue<T> _queue;
    std::mutex mtx;
    public:
        thread_safe_queue(){}
        void push(T value){
            std::lock_guard<std::mutex> lock(mtx);
            _queue.push(value);
        }
        T pop(){
            std::lock_guard<std::mutex> lock(mtx);
            T res = _queue.front();
            _queue.pop();
            return res;
        }
};


//Linked-List Queue
//Use pop only for head, push only for tail
template<typename T>
class linked_list_queue {
    class node {
    public:
        node(T init_value) : value(init_value), next(nullptr) {}
        T value;
        node* next;
    };

    node* head;
    node* tail;

public:
    linked_list_queue() {
        head = tail = new node(0); // Dummy node
    }

    void push(T value) {
        node* tmp = new node(value);
        tmp->next = nullptr;
        tail->next = tmp;
        tail = tmp;
    }

    bool pop(T& value) {
        node* old_head = head;
        node* new_head = old_head->next;

        if (new_head == nullptr) {
            return false; // Queue is empty
        }

        value = new_head->value; // Retrieve value from the node to be popped
        head = new_head; // Move head to the next node
        delete old_head; // Delete the old dummy head node

        return true;
    }
};

//Thread-safe linked-list queue
//Use the two mutex for each head and tail so it can push and pop simultaneously
template<typename T>
class safe_llq {
    class node {
    public:
        node(T init_value) : value(init_value), next(nullptr) {}
        T value;
        node* next;
    };

    node* head;
    node* tail;
    std::mutex head_mtx;
    std::mutex tail_mtx;

public:
    safe_llq() {
        head = tail = new node(0); // Dummy node
    }

    void push(T value) {
        node* tmp = new node(value);
        tmp->next = nullptr;
        std::lock_guard<std::mutex> tail_lock(tail_mtx);
        tail->next = tmp;
        tail = tmp;
    }

    bool pop(T& value) {
        std::lock_guard<std::mutex> head_lock(head_mtx);
        node* old_head = head;
        node* new_head = old_head->next;

        if (new_head == nullptr) {
            return false; // Queue is empty
        }

        value = new_head->value; // Retrieve value from the node to be popped
        head = new_head; // Move head to the next node
        delete old_head; // Delete the old dummy head node

        return true;
    }
};



int main(){
    
    return 0;
}