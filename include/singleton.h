//
// Created by SISI5 on 2025/7/30.
//

#ifndef FORREST_INCLUDE_SINGLETON_H
#define FORREST_INCLUDE_SINGLETON_H

namespace forrest{

template<typename T, typename V = void, int idx = 0>
class CSingleton {
public:
  static T* GetInstance() {
    static T instance;
    return &instance;
  }
};



}

#endif //FORREST_INCLUDE_SINGLETON_H
