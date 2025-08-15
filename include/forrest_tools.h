//
// Created by SISI5 on 2025/7/29.
//

#ifndef FORREST_INCLUDE_FORREST_TOOLS_H
#define FORREST_INCLUDE_FORREST_TOOLS_H

#include <mutex>
#include <shared_mutex>

namespace ConcurrencyTools {
  typedef std::unique_lock<std::shared_mutex> WriteLock;
  typedef std::shared_lock<std::shared_mutex> ReadLock;
  typedef std::shared_mutex RWMutex;

  typedef std::lock_guard<std::mutex> Lock;
  typedef std::mutex Mutex;
}





#endif //FORREST_INCLUDE_FORREST_TOOLS_H
