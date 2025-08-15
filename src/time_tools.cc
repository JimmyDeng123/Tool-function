//
// Created by SISI5 on 2025/8/10.
//




#include "time_tools.h"

namespace forrest{

int64_t GetNowMs(){
  return duration_cast<std::chrono::milliseconds>(
      std::chrono::system_clock::now().time_since_epoch()
  ).count();
}

}