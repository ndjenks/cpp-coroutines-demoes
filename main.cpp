#include <coroutine>
#include <cstdlib>
#include "scoppedLogger.h"

struct Task {
    // Compiler expects an object with this exact name
    struct promise_type {
        Task get_return_object(){LOGF(); return {Task(std::coroutine_handle<promise_type>::from_promise(*this))};};
        auto initial_suspend() {LOGF(); return std::suspend_never{};};
        auto final_suspend() noexcept {LOGF(); return std::suspend_always{};};
        void unhandled_exception() {std::abort();}
        void return_value(int value) {LOGF(); returned_value = value;};
        auto yield_value(int value) {LOGF(); yielded_value = value; return std::suspend_always{};};

        int yielded_value;
        int returned_value;
    };

    // Handle to control the promise_type from outside
    // f.ex resume or destroy coroutine or check if task is done
    std::coroutine_handle<promise_type> handle;

    ~Task() {
        if (handle)
            handle.destroy();
    }
    auto operator=(Task&&) = delete;

    // helper functions to get infos from promise_type
    int get_returned_value() {return handle.promise().returned_value;}
    int get_yielded_value() {return handle.promise().yielded_value;}
    bool resume() {
        handle.resume();
        return handle.done();
    }
};

Task f() {
    LOGF();
    co_yield 2;
    co_return 42;
}

int main() {
    LOGF();
    auto task = f();
    /*if (task.resume())
        LOG(task.get_yielded_value());*/
    //std::cout << "print returned value: " << std::endl;
    LOG(task.get_returned_value());
    return 0;
}