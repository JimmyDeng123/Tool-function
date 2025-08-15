//
// Created by SISI5 on 2025/8/12.
//

#ifndef FORREST_INCLUDE_FORREST_SCHEDULER_H
#define FORREST_INCLUDE_FORREST_SCHEDULER_H

#include "forrest_tools.h"
#include "forrest/forrest_init.h"
#include "fiber.h"

#include <deque>
#include <string>

#include <optional>
#include <utility>


namespace forrest {

INIT_DEL(scheduler)



template<class T>
class SchedulerTemplate{
public:
  typedef ConcurrencyTools::Mutex MutexType;

  SchedulerTemplate(int thread_count, std::string name)
  : thread_count_(thread_count), name_(std::move(name)), idle_thread_(thread_count)
  {
    worker_threads_.reserve(thread_count);
  }

  virtual ~SchedulerTemplate() {
    waitThreadQuit();
  }

  void schedule(T && val) {

        if (is_stopping)
          return;

    bool need_tickle = false;
    {
      ConcurrencyTools::Lock lock(mtx_);
      need_tickle = tasks_.empty() && idle_thread_ != 0;
      tasks_.push_back(std::move(val));
    }

    if (need_tickle) {
      tickle();
    }
  }



  virtual void start() = 0;
  virtual void stop() = 0;

protected:

protected:
  void waitThreadQuit(){
    for(auto &t : worker_threads_) {
      if (t.joinable()) {
        t.join();
      }
    }
  }

  virtual void initThreadPool() = 0;
  virtual std::optional<T> getTask() = 0;
  virtual void tickle() = 0;
  virtual void idle() = 0;
  virtual void event_loop() = 0;

  virtual bool stopping() = 0;

  const int thread_count_;
  const std::string name_;

  std::atomic<int> idle_thread_;

  bool is_running_{};
  bool is_stopping{};



  std::vector<std::thread>  worker_threads_;

  std::deque<T> tasks_;
  MutexType  mtx_;
};




class FORREST_API FiberScheduler : public SchedulerTemplate<forrest::Fiber::ptr> {

public:
  FiberScheduler(int thread_count, std::string name);
  ~FiberScheduler() override;

  void schedule(std::function<void()> &&cb);
//  void schedule(forrest::Fiber::ptr &&value);

  void start()override;

  // schedule the fiber in the queue.
  void stop()override;


private:
  void initThreadPool() override;
  std::optional<forrest::Fiber::ptr> getTask() override;
  void tickle() override;
  void idle() override;

protected:
  void event_loop() override;

  bool stopping() override;

protected:
  void * iocp_{};
};

}

#endif //FORREST_INCLUDE_FORREST_SCHEDULER_H
