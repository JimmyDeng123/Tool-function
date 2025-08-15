//
// Created by SISI5 on 2025/8/6.
//


#include "forrest/forrest_init.h"
#include "forrest/forrest_info.h"

#include "config.h"
#include "forrest_log.h"
#include "fiber.h"
#include "forrest_scheduler.h"

#include "forrest_thread.h"

#include <filesystem>


#include <iostream>

namespace forrest {


#define FORREST_ALL_ITEM \
  INIT_ITEM(config); \
  INIT_ITEM(log);        \
  INIT_ITEM(fiber);      \
  INIT_ITEM(scheduler);  \
  INIT_ITEM(thread);


static void PreFrameInit();

static void PreFramInit_sec();


FORREST_API void FORREST_PRE_INIT() {

  PreFrameInit();

#define INIT_ITEM(item) ::forrest::item::PreInitModule()
  FORREST_ALL_ITEM
#undef INIT_ITEM


  PreFramInit_sec();

}

FORREST_API void FORREST_INIT() {
}



static void PreFrameInit() {
  // read the frame config file.
  [[maybe_unused]]
  auto conf = Config_LookUp(App_Info, "system.app_main", { .logdir = "." }, "this frame dll main information.");

  try{

    auto node = YAML::LoadFile("../config/forrest.yaml");

    Config::GetInstance()->update(node);

  }catch (...) {
//    std::cout << "Config file not found." << std::endl;
  }

}



static void PreFramInit_sec() {

  try{

    auto node = YAML::LoadFile("../config/forrest.yaml");

    Config::GetInstance()->update(node);

  }catch (...) {
    LOGERROR("Update from file error.");
  }



}
}

