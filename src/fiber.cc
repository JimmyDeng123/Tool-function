#include "fiber.h"
#include <cassert>
#include "config.h"

#include "forrest_log.h"
#include <atomic>


namespace forrest {
namespace fiber {

void PreInitModule() {
  Config_LookUp(size_t, "system.fiber.stack_size", 128 * 1024,
      "the stack size of each fiber, default is 128k");
}

void init() {
}


}
}


namespace forrest {

static std::atomic<size_t> g_fiber_id{0};

// Thread local storage for the current fiber and scheduler's rsp
// This is used to switch between fibers and the scheduler
// when a fiber yields or is resumed.
//thread_local void* t_scheduler_rsp = nullptr;
thread_local Fiber* t_fiber = nullptr;


Fiber::FiberPool * Fiber::GetFiberPool(){

  static Fiber::FiberPool s_fiber_pool;

  return &s_fiber_pool;
}


Fiber::ptr Fiber::GetSelfPtr() {
  assert(t_fiber && "t_fiber must be the task");

  return t_fiber->shared_from_this();
}


Fiber::Fiber(std::function<void()> &cb)
    : stack_size_(
    Config_LookUp(size_t, "system.fiber.stack_size", 128 * 1024,
                  "the stack size of each fiber, default is 128k")->getValue()
    )
    , cb_(std::move(cb))
    , id_(++g_fiber_id) {
  stack_guard_ = std::make_unique<uint8_t[]>(stack_size_ + 16);
//  memset(stack_guard_.get(), 0, stack_size_);
  sp_ = make_fcontext(stack_guard_.get() + stack_size_, stack_size_, &Fiber::MainFunc);

}


Fiber::Fiber(std::function<void()> &&cb)
    : stack_size_(
    Config_LookUp(size_t, "system.fiber.stack_size", 128 * 1024,
                  "the stack size of each fiber, default is 128k")->getValue()
)
    , cb_(std::move(cb))
    , id_(++g_fiber_id) {
  stack_guard_ = std::make_unique<uint8_t[]>(stack_size_ + 16);
//  memset(stack_guard_.get(), 0, stack_size_);
  sp_ = make_fcontext(stack_guard_.get() + stack_size_, stack_size_, &Fiber::MainFunc);

}

Fiber::~Fiber(){
  assert(state_ == FiberState::INITIAL || state_ == FiberState::TERMINATED || state_ == FiberState::EXCEPTION);
}

void Fiber::reset(std::function<void()> cb) {
  assert(state_ == FiberState::TERMINATED || state_ == FiberState::INITIAL || state_ == FiberState::EXCEPTION);

  cb_ = std::move(cb);
  memset(stack_guard_.get(), 0, stack_size_);
  sp_ = make_fcontext(stack_guard_.get() + stack_size_, stack_size_, &Fiber::MainFunc);

  state_ = FiberState::INITIAL;
}

void Fiber::resume() {

  assert(state_ == FiberState::READY || state_ == FiberState::INITIAL || state_ == FiberState::SUSPENDED);

  pre_fiber_ = t_fiber;
  t_fiber = this;

  state_ = FiberState::RUNNING;
  jump_fcontext(&sc_sp_, sp_);

}

void Fiber::FiberYield(FiberState state) {
    assert(t_fiber);
    assert(t_fiber->state_ == FiberState::RUNNING && "cannot yield a fiber that is not running");
    auto cur = t_fiber;
    cur->state_ = state;
    t_fiber = nullptr;
    t_fiber = cur->pre_fiber_;
    jump_fcontext(&cur->sp_, cur->sc_sp_);
}


void Fiber::MainFunc() {
    // try catch std::exception and other
    try {
        t_fiber->cb_();
        t_fiber->cb_ = nullptr;
        t_fiber->state_ = FiberState::TERMINATED;
    } catch (std::exception& ex) {
        t_fiber->state_ = FiberState::EXCEPTION;
        LOGERROR("Fiber Except: {} fiber_id= {}", ex.what(), t_fiber->id_);
    } catch (...) {
        t_fiber->state_ = FiberState::EXCEPTION;
        LOGERROR("Fiber Except: unknown fiber_id= {}", t_fiber->id_);
    }

    // Yield back to scheduler
    auto cur = t_fiber;
    cur->state_ = FiberState::TERMINATED;
    t_fiber = nullptr;
    t_fiber = cur->pre_fiber_;
    jump_fcontext(&cur->sp_, cur->sc_sp_);

    assert(false && "never reach fiber main func end");
    LOGCRITICAL("never reach fiber main func end");
    
}



}