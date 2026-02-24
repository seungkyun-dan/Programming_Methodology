#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
//#include <atomic>

//std::atomic<int> output
//Now output is atomic which works as automatically locked variable
//Atomic is useful for short operations. normal < atomic < lock

std::mutex global_mutex;

//Lock gaurd
//In sake to prevent circumstances of forgetting the global_mutex.unlock() -> Which will make the process stuck
template <class T>
class lock_guard{
    public:
        lock_guard(T& item):thing(item) {thing.lock();}
        ~lock_guard(){
            thing.unlock();
        }
        //Additional safeguard to prevent accidential copying code in the main()
        lock_guard(lock_guard const&) = delete;
        lock_guard& operator=(lock_guard const&) = delete;

    private:
        T& thing; //It is using the reference because the global_mutex is forbidden to be copied
};

//Thread gaurd
//To prevent forgetting the thread.join() for each thread in the vector threads
class thread_guard{
    std::thread& t;
    public:
        thread_guard(std::thread &t_):t(t_) {}
        ~thread_guard(){
            if(t.joinable()){
                t.join();
            }
        }
        thread_guard(thread_guard const&) = delete;
        thread_guard& operator=(thread_guard const&) = delete;
};

//Counting zeros
void counter(int* input, int start, int size, int* output)
{
    for(int i=0; i<size; i++) {
        if(input[start+i]==0) {
            lock_guard<std::mutex> guard(global_mutex); // (2) The ctor locks the global_mutex
            //(1) global_mutex.lock(); //Since there is only one mutex, other threads should wait turn to lock the mutex.
            (*output)++; //It references the output at the same time in different threads which leads to race condition.
            //(1) global_mutex.unlock();
            //(2) the destructor unlocks the global_mutex
        }
    }
}

//Dead Lock
class int_wrapper{
    public:
        int_wrapper(int val):val(val) {}
        std::mutex m; //Now every obj has its own mutex
        int val;
};

void swap(int_wrapper& v1, int_wrapper& v2){
    //To prevent the deadlock, make the v1 and v2 sequential in right order.
    std::lock(v1.m, v2.m); 
    //v1.m.lock(); //Lock the mutex of v1
    //v2.m.lock(); //Lock the mutex of v2
    //Additional implementation can be lock_guard
    //lock_guard<std::mutex> lock_v1(v1.m,std::adopt_lock);
    //lock_guard<std::mutex> lock_v2(v2.m,std::adopt_lock); ->adopt_lock indicates mutexes are already locked (ctor doesn't have to lock them)
    
    std::swap(v1.val,v2.val);
    v1.m.unlock();
    v2.m.unlock();
}

int main()
{
    const int N = 1048576; 
    const int NT = 4;
    int *array = new int[N];

    for(int i=0; i<N; i++) {
        array[i] = 0;
    }

    int count = 0;
    std::vector<std::thread> threads; //Make the vector of threads.
    std::vector<thread_guard> guards;
    for(int t=0; t<NT; t++) {
        //assume N is a multiple of NT
        int size = N/NT; //Allocating each workloads
        int start = t*size; //Allocate each threads' starting point
        threads.push_back(std::thread(counter, array, start, size, &count)); //threads assign thread to each element.
        //threads.push_back(std::thread t(set_object(), &a)) <Function object>
        //threads.push_back(std::thread t([](int*target){*target = 1;},&b)) <Lambda expression> -> Creating a function inline
        //guards.push_back(threads.back()) -> Add guard to each thread
        //-> Now we don't actually don't have to manually implement the join below.
    }
    //t = thread's index 0 ~ NT-1

    for(std::thread& thread : threads) { //It indicates the threads to make the 
        thread.join(); //Wait until every threads are joined
        //thread.detach(); -> Main functions keep goes regardless of the completence of each thread. -> It doesn't use memory for saving each threads
    }

    int_wrapper a(0); //a is an int_wrapper object having val=0 (ctor)
    int_wrapper b(1); //b is an int_wrapper object having val=1 (ctor)

    for(int i=0;i<10000;i++){
        std::cout << "start iteration" << i << std::endl;
        std::thread t1(swap, std::ref(a), std::ref(b));
        std::thread t2(swap, std::ref(b), std::ref(a));
        //Without extra implementation, the Deadlock is occurred, t1's v1(a) locks a's mutex and t2's v1(b) locks b's mutex
        //Both of them try to lock v2's mutex (a, b respectively) but have to wait since both of them are locked, and both of them are unlocked yet.
        t1.join();
        t2.join();
        std::cout << "swap operation done\n a: " << a.val << "\t x: " << b.val << std::endl;
    }

    std::cout << "there are " << count << " zeros" << std::endl;
}