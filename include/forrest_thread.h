//
// Created by SISI5 on 2025/8/13.
//

#ifndef FORREST_INCLUDE_FORREST_THREAD_H
#define FORREST_INCLUDE_FORREST_THREAD_H

#include "forrest/forrest_init.h"

#include <string>

namespace forrest{

INIT_DEL(thread)




class Thread{
public:

  static const std::string & GetThreadName();
  static void SetThreadName(std::string name);
};

}


#endif //FORREST_INCLUDE_FORREST_THREAD_H
