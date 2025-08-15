//
// Created by SISI5 on 2025/8/15.
//

#ifndef FORREST_INCLUDE_FORREST_IOM_H
#define FORREST_INCLUDE_FORREST_IOM_H


#include "forrest/forrest.h"
#include "forrest_scheduler.h"
#include "forrest_timer.h"

namespace forrest{


class FORREST_API Forrest_IOM : public Timer, public FiberScheduler{

public:
  explicit Forrest_IOM(int thread_count, std::string name);

  static Forrest_IOM * GetThis();

protected:

  void event_loop() override;
  void idle() override;


};



}


#endif //FORREST_INCLUDE_FORREST_IOM_H
