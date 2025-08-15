
#ifndef FORREST_INCLUDE_OBJECT_POOL_H
#define FORREST_INCLUDE_OBJECT_POOL_H


#include "forrest_tools.h"
#include <stack>
#include <memory>

template<typename T, int MAX_SIZE = 200, typename MutexType = ConcurrencyTools::Mutex>
class ObjectPool {
public:
    typedef std::shared_ptr<T> ptr;

    template<typename... Args>
    ptr acquire(Args&&... args) {
        ConcurrencyTools::Lock lock(mutex_);
        if (pool_.empty()) {
            return std::make_shared<T>(std::forward<Args>(args)...);
        }
        ptr obj = pool_.top();
        pool_.pop();

        obj->reset(std::forward<Args>(args)...);

        return obj;
    }

    void release(ptr obj) {
        ConcurrencyTools::Lock lock(mutex_);
        if (pool_.size() < MAX_SIZE) {
            pool_.push(obj);
        }
    }

private:
    MutexType mutex_;
    std::stack<ptr> pool_;

};


#endif // FORREST_INCLUDE_OBJECT_POOL_H