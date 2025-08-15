#ifndef FORREST_INCLUDE_FIBER_H
#define FORREST_INCLUDE_FIBER_H

#include "forrest/forrest.h"


#include "object_pool.h"
#include "forrest/forrest_init.h"

// #include "fcontext.h"
#include "fcontext.h"
#include <functional>

#include <memory>


namespace forrest {


INIT_DEL(fiber)



enum class FiberState : int {
    INITIAL,
    READY,
    RUNNING,
    SUSPENDED,
    TERMINATED,
    EXCEPTION
};


class FORREST_API Fiber :  public std::enable_shared_from_this<Fiber> {

public:
    typedef std::shared_ptr<Fiber> ptr;

    using   FiberPool = ObjectPool<Fiber, 200, ConcurrencyTools::Mutex>;

   explicit Fiber(std::function<void()> &cb);

  explicit Fiber(std::function<void()> &&cb);

   ~Fiber();

   void reset(std::function<void()> cb);

   void resume();

    [[nodiscard]] FiberState getState() const {
        return state_;
    }

   static FiberPool * GetFiberPool();


    static ptr GetSelfPtr();
public:
    
    static void FiberYield(FiberState state = FiberState::SUSPENDED);

private:
    static void MainFunc();


private:
    const size_t stack_size_;
    std::function<void()> cb_;
    const size_t id_;
    FiberState state_ = FiberState::INITIAL;
    std::unique_ptr<uint8_t[]> stack_guard_;
    void* sp_{};
    void *sc_sp_{};

    Fiber * pre_fiber_{};
};






}


#endif //FORREST_INCLUDE_FIBER_H