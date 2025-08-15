//
// Created by SISI5 on 2025/7/28.
//

#include "forrest_log.h"
#include "forrest/forrest_info.h"

#include "forrest_tools.h"
#include "config.h"

#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <iostream>


namespace forrest {
static void InitThreadPool(std::size_t queue_size = 8196, std::size_t thread_count = 1);
}



namespace forrest {
namespace log {
void PreInitModule() {

  forrest::InitThreadPool();

}

void init() {

}

}
}





namespace forrest {


static void InitThreadPool(std::size_t queue_size, std::size_t thread_count) {
  spdlog::init_thread_pool(queue_size, thread_count);
}

FORREST_API std::shared_ptr<spdlog::logger> GetLogger(const std::string& logger_name) {
  auto logger = spdlog::get(logger_name);
  if (logger)[[likely]] {
    return logger;
  }

  const auto & app_info = Config_LookUp(App_Info, "system.app_main", {}, "main config") -> getValue();

  std::string filename = app_info.logdir + "/" + logger_name;

  auto sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(filename, 19, 56);
  logger = std::make_shared<spdlog::async_logger>(
      logger_name,
      sink,
      spdlog::thread_pool(),
      spdlog::async_overflow_policy::block);

  logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");

  logger->set_level(spdlog::level::debug);
  spdlog::register_logger(logger);

  logger->flush_on(spdlog::level::info);

  return logger;
}


FORREST_API void Shutdown() {
  spdlog::shutdown();
}


} // namespace forrest
