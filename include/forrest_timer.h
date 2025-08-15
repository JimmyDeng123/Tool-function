//
// Created by SISI5 on 2025/8/10.
//

#ifndef FORREST_INCLUDE_FORREST_TIMER_H
#define FORREST_INCLUDE_FORREST_TIMER_H

#include "forrest_tools.h"
#include "forrest/forrest.h"

#include <functional>
#include <memory>
#include <map>


namespace forrest {

class FORREST_API Timer {
  typedef ConcurrencyTools::Mutex MutexType;

public:
class FORREST_API TimerUnit : public std::enable_shared_from_this<TimerUnit>{
public:
    typedef std::shared_ptr<TimerUnit> ptr;
    typedef std::function<void()> CallBackType;

    friend class Timer;

    static std::pair<size_t, ptr> make_TimerUnit(size_t ms, CallBackType callback, Timer* timer_ptr);

    void refresh();

    void cancel();


private:
    void refreshments();

    size_t start;
    size_t delay;
    size_t trigger;
    CallBackType cb;

    std::multimap<size_t, TimerUnit::ptr>::iterator it;
    bool valid{};
  private:
    Timer *timer_ptr_;
  };

   TimerUnit::ptr addTimer(size_t ms, TimerUnit::CallBackType cb);


   void refreshTimer(const TimerUnit::ptr &handle);

   void deleteTimer(const TimerUnit::ptr &handle);
   void cancelTimer(const TimerUnit::ptr &handle);

protected:
  size_t getDiffCount();

   std::vector<TimerUnit::CallBackType> getTriggerCallBack();

private:
  MutexType mtx_;
  std::multimap<size_t, TimerUnit::ptr> data_;
};

}

#endif //FORREST_INCLUDE_FORREST_TIMER_H
