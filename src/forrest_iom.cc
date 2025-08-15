//
// Created by SISI5 on 2025/8/15.
//

#include "forrest_iom.h"
#include "forrest_log.h"

#include <windows.h>


namespace forrest{

thread_local Forrest_IOM * t_iom{};

Forrest_IOM::Forrest_IOM(int thread_count, std::string name)
  : FiberScheduler(thread_count, name)
{

}

Forrest_IOM * Forrest_IOM::GetThis(){
  return t_iom;
}


void Forrest_IOM::event_loop() {
  t_iom = this;
  FiberScheduler::event_loop();
}


void Forrest_IOM::idle() {

  DWORD bytesTransferred;
  ULONG_PTR completionKey;
  LPOVERLAPPED overlapped;

  auto wait_time = (uint32_t)getDiffCount();

  BOOL result = GetQueuedCompletionStatus(
      iocp_,
      &bytesTransferred,
      &completionKey,
      &overlapped,
      wait_time
  );

  if (!result) {
//    LOGERROR( "GetQueuedCompletionStatus failed: {}", GetLastError());
  }

  auto cbs = getTriggerCallBack();
  for (auto & cb : cbs) {
    schedule(std::move(cb));
  }
  cbs.clear();

}


}