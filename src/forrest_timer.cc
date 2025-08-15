//
// Created by SISI5 on 2025/8/10.
//

#include "forrest_timer.h"

#include "time_tools.h"

namespace forrest {

std::pair<size_t, Timer::TimerUnit::ptr> Timer::TimerUnit::make_TimerUnit(size_t ms, CallBackType callback, Timer* timer_ptr) {

  auto v = std::make_shared<TimerUnit>();
  v->cb.swap(callback);
  v->start = forrest::GetNowMs();
  v->delay = ms;
  v->trigger = v->start + ms;

  v->timer_ptr_ = timer_ptr;

  return {v->trigger, v};
}


void Timer::TimerUnit::refresh() {

  return timer_ptr_->refreshTimer(shared_from_this());
}

void Timer::TimerUnit::refreshments(){
  start = GetNowMs();
  trigger = start + delay;
}

void Timer::TimerUnit::cancel(){
  return timer_ptr_->cancelTimer(shared_from_this());
}



Timer::TimerUnit::ptr Timer::addTimer(size_t ms, TimerUnit::CallBackType cb) {
  ConcurrencyTools::Lock lock(mtx_);
  auto &&object = TimerUnit::make_TimerUnit(ms, cb, this);
  auto it = data_.insert(object);
  object.second->it = it;
  object.second->valid = true;
  return object.second;
}


void Timer::refreshTimer(const TimerUnit::ptr &handle) {

  ConcurrencyTools::Lock lock(mtx_);
  if (!handle->valid)
    return;
  data_.erase(handle->it);
  handle->refreshments();

  auto it = data_.insert({handle->trigger, handle});
  handle->it = it;
  handle->valid = true;
}

void Timer::deleteTimer(const TimerUnit::ptr &handle) {
  return cancelTimer(handle);
}

void Timer::cancelTimer(const TimerUnit::ptr &handle) {

  ConcurrencyTools::Lock  lock(mtx_);

  if (!handle->valid) return;

  data_.erase(handle->it);
  handle->valid = false;
  handle->cb = nullptr;
}



FORREST_API std::vector<Timer::TimerUnit::CallBackType> Timer::getTriggerCallBack(){
  ConcurrencyTools::Lock  lock(mtx_);

  std::vector<Timer::TimerUnit::CallBackType> res;

  auto now_ms = GetNowMs();

  auto end_it = data_.upper_bound(now_ms);

  for (auto it = data_.begin(); it != end_it; ++it) {
    res.push_back(std::move(it->second->cb));
    it->second->valid = false;
  }

  data_.erase(data_.begin(), end_it);

  return res;
}


size_t Timer::getDiffCount()  {
  ConcurrencyTools::Lock lock(mtx_);

  if (data_.empty()) return ~0;

  auto now_ms = (size_t)GetNowMs();
  auto trigger = data_.cbegin()->second->trigger;

  if (now_ms >= trigger) return 0;

  return trigger - now_ms;

  return 0;
}

}