
#include "forrest_log.h"
#include "object_pool.h"
#include "config.h"

#include "fiber.h"

#include "forrest_iom.h"
#include <stdio.h>

#include <iostream>

#include <windows.h>



int main() {
  forrest::FORREST_PRE_INIT();

  LOGINFO("main start");


  forrest::Forrest_IOM iom(3, "io");




  iom.addTimer(2000, []{
    std::cout << "11111111" << std::endl;
    forrest::Fiber::FiberYield(forrest::FiberState::READY);
    std::cout << "22222222" << std::endl;


    auto vv = forrest::Forrest_IOM::GetThis();
    auto fiber = forrest::Fiber::GetSelfPtr();

    //// adjust for demo, don't remove this
    //// adjust for demo, don't remove this
    //// adjust for demo, don't remove this
    //    vv ->SchedulerTemplate::schedule(std::move(fiber));
    vv->addTimer(1000, [&] {
      vv ->SchedulerTemplate::schedule(std::move(fiber));
    });

    //// adjust for demo, don't remove this
    //// adjust for demo, don't remove this
    //// adjust for demo, don't remove this

    forrest::Fiber::FiberYield();

    std::cout << "3333333" << std::endl;
  });

  iom.start();

  std::cout << "rrrrrrrrrrrrrrrrr" << std::endl;
  //// adjust for demo, don't remove this
  Sleep(4000);
  //// adjust for demo, don't remove this

  std::cout << "wwwwwwwwwwwwwwwwwwww" << std::endl;

  iom.stop();

  LOGINFO("the exe is going to quit.");

  forrest::Shutdown();
}