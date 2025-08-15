//
// Created by SISI5 on 2025/8/13.
//

#include "forrest_scheduler.h"

#include <utility>
#include "forrest_log.h"

#include "forrest_thread.h"

#ifdef WIN32
#include <windows.h>
#endif

namespace forrest{
namespace scheduler{


void PreInitModule() {

}

void init() {
}

}
}



namespace forrest{


void FiberScheduler::schedule(std::function<void()> &&cb){
  auto && fiber = Fiber::GetFiberPool()->acquire(std::move(cb));
  SchedulerTemplate::schedule(std::move(fiber));
}




void FiberScheduler::start() {
  initThreadPool();
}

void FiberScheduler::stop() {
//  ConcurrencyTools::Lock lock(mtx_);
  is_stopping = true;

  for (int idx = 0; idx < thread_count_; ++idx) {
    tickle();
  }

  waitThreadQuit();
  // wait
}


void FiberScheduler::initThreadPool() {
  {
    ConcurrencyTools::Lock lock(mtx_);
    if (is_running_)
      return;
    is_running_ = true;
  }

  for(int idx = 0; idx < thread_count_; ++idx) {
    std::string worker_name =  "WorkerThread-" + std::to_string(idx);
    worker_threads_.emplace_back([this, worker_name]() {
      forrest::Thread::SetThreadName(worker_name);
      event_loop();
    });
  }
}


std::optional<forrest::Fiber::ptr>  FiberScheduler::getTask() {

  ConcurrencyTools::Lock  lock(mtx_);

  if (tasks_.empty())
    return std::nullopt;

  std::optional<forrest::Fiber::ptr> result;
  result.emplace(std::move(tasks_.front()));
  tasks_.pop_front();

  return result;
}


void  FiberScheduler::tickle() {
  PostQueuedCompletionStatus(iocp_, 0, 0, nullptr);
}


void  FiberScheduler::idle() {
  DWORD bytesTransferred;
  ULONG_PTR completionKey;
  LPOVERLAPPED overlapped;

  BOOL result = GetQueuedCompletionStatus(
      iocp_,
      &bytesTransferred,
      &completionKey,
      &overlapped,
      INFINITE
  );

  if (!result) {
    LOGERROR( "GetQueuedCompletionStatus failed: {}", GetLastError());
  }
}



void  FiberScheduler::event_loop() {

    while(!stopping()) {
      auto task = getTask();
      if (!task) {
        if(is_stopping)[[unlikely]]
          continue;

        idle();
        continue;
      }

      --idle_thread_;
      auto && fiber = *task;
      fiber->resume();

      switch(fiber->getState()) {

      case FiberState::INITIAL:
      case  FiberState::READY:
//        schedule(&fiber);
        SchedulerTemplate::schedule(std::move(fiber));
        break;

      case  FiberState::SUSPENDED:
        break;

      case  FiberState::RUNNING:
        LOGERROR("the state should not be running.");
        break;

      case  FiberState::TERMINATED:
      case  FiberState::EXCEPTION:
        forrest::Fiber::GetFiberPool()->release(fiber);
        fiber.reset();
        break;


      default:
        LOGERROR("the new item add, but not update the case.");

      }

      ++idle_thread_;
    }
}


bool FiberScheduler::stopping() {
  ConcurrencyTools::Lock  lock(mtx_);
  return is_stopping && tasks_.empty();
}



FiberScheduler::FiberScheduler(int thread_count, std::string name) :
    SchedulerTemplate(thread_count, std::move(name))
{
  iocp_ = CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0, 0);
  if (!iocp_) {
    LOGERROR("CreateIoCompletionPort failed");
  }
}

FiberScheduler::~FiberScheduler(){

  waitThreadQuit();

  CloseHandle(iocp_);
  iocp_ = nullptr;
}


}