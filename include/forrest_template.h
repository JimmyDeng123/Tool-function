//
// Created by SISI5 on 2025/7/30.
//

#ifndef FORREST_INCLUDE_FORREST_TEMPLATE_H
#define FORREST_INCLUDE_FORREST_TEMPLATE_H

#include "forrest_tools.h"
#include <functional>

// map  unordered_map
template<template<class ...>class Container, typename key, typename val>
class RWContainerWrapper{
public:
  typedef Container<key, val> ContainerType;
  typedef key KeyType;
  typedef val ValType;

  typedef std::function<bool(KeyType)> Condition;

  typedef ConcurrencyTools::RWMutex RWMutexType;


  void forEach(const std::function<void(const KeyType & str, const ValType &p)>& func) {
    ConcurrencyTools::ReadLock lock(rw_mutex_);
    for (const auto & [key, val] : data_) {
      func(key, val);
    }
  }

  void put(const KeyType & kk, const ValType & vv) {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    data_[kk] = vv;
  }


  [[nodiscard]]ValType putAndCheck(const KeyType & kk, const ValType & vv) {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    auto [it, inserted] = data_.try_emplace(kk, vv);
    return it->second;
  }


  ValType get(const KeyType& kk) {
    ConcurrencyTools::ReadLock lock(rw_mutex_);
    const auto it = data_.find(kk);
    if (it != data_.cend()) return it -> second;

    return ValType();
  }

  void swap(ContainerType & data) {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    data_.swap(data);
  }

  void clear() {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    data_.clear();
  }

  ContainerType getAndClear() {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    ContainerType res;
    res.swap(data_);
    return res;
  }

  ContainerType getCondition(Condition cond) {
    ConcurrencyTools::ReadLock lock(rw_mutex_);
    ContainerType res;
    for (const auto & item : data_) {
      if (cond(item.first)) res[item.first] = item.second;
    }
    return res;
  }

  ContainerType getConditionAndClear(Condition cond) {
    ConcurrencyTools::WriteLock lock(rw_mutex_);
    ContainerType res;

    for(auto it = data_.begin(); it != data_.cend();) {
      if (!cond(it->first)) {
        ++it;
        continue;
      }

      res.emplace(std::move(it->first), std::move(it->second));
      it = data_.erase(it);
    }

    return res;
  }

protected:
  RWMutexType rw_mutex_;
  ContainerType  data_;
};





#endif //FORREST_INCLUDE_FORREST_TEMPLATE_H
