//
// Created by SISI5 on 2025/8/13.
//

#include "forrest_thread.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#include <cstring>
#endif


namespace forrest{
namespace  thread{


void PreInitModule() {

}

void init() {
}




}
}



namespace forrest{

thread_local std::string t_thread_name;



const std::string & Thread::GetThreadName() {
  return t_thread_name;
}


void Thread::SetThreadName(std::string name){

#ifdef _WIN32
  std::wstring wname(name.begin(), name.end());
  SetThreadDescription(GetCurrentThread(), wname.c_str());
#else
  pthread_setname_np(pthread_self(), name.substr(0, 15).c_str());
#endif

  t_thread_name = std::move((name));
}

}