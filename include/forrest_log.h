//
// Created by SISI5 on 2025/7/28.
//

#ifndef FORREST_INCLUDE_FORREST_LOG_H
#define FORREST_INCLUDE_FORREST_LOG_H

#include <memory>
#include <string>
#include "spdlog/spdlog.h"

#include "forrest/forrest.h"

#include "forrest/forrest_init.h"


#ifndef FORREST_FILE_MACRO
#define FORREST_FILE_MACRO __FILE__
#endif

#define CONFIG_STRINGIFY(x) #x
#define CONFIG_TOSTRING(x) CONFIG_STRINGIFY(x)
#define CONFIG_FILE_AND_LINE  "  ["  FORREST_FILE_MACRO ":" CONFIG_TOSTRING(__LINE__) "]"

namespace forrest{

INIT_DEL(log);

// 获取 logger（一般用于自定义 logger 名称时）
FORREST_API std::shared_ptr<spdlog::logger> GetLogger(const std::string& logger_name);

// 主动关闭，释放资源
FORREST_API void Shutdown();

}



#define MSGDEBUG(filename, fmt, ...) \
  forrest::GetLogger(filename) -> debug(fmt CONFIG_FILE_AND_LINE,  ##__VA_ARGS__)

#define MSGINFO(filename, fmt, ...) \
  forrest::GetLogger(filename) -> info(fmt CONFIG_FILE_AND_LINE,  ##__VA_ARGS__)


#define MSGWARN(filename, fmt, ...) \
  forrest::GetLogger(filename) -> warn(fmt CONFIG_FILE_AND_LINE,  ##__VA_ARGS__)

#define MSGERROR(filename, fmt, ...) \
  forrest::GetLogger(filename) -> error(fmt CONFIG_FILE_AND_LINE,  ##__VA_ARGS__)


#define MSGCRITICAL(filename, fmt, ...) \
  forrest::GetLogger(filename) -> critical(fmt CONFIG_FILE_AND_LINE,  ##__VA_ARGS__)


/// filename 默认是 "root"
#define LOG_FILE_NAME_ROOT "root.txt"
#define LOGDEBUG(fmt, ...) MSGDEBUG(LOG_FILE_NAME_ROOT, fmt, ##__VA_ARGS__)
#define LOGINFO(fmt, ...) MSGINFO(LOG_FILE_NAME_ROOT, fmt, ##__VA_ARGS__)
#define LOGWARN(fmt, ...) MSGWARN(LOG_FILE_NAME_ROOT, fmt, ##__VA_ARGS__)
#define LOGERROR(fmt, ...) MSGERROR(LOG_FILE_NAME_ROOT, fmt, ##__VA_ARGS__)
#define LOGCRITICAL(fmt, ...) MSGCRITICAL(LOG_FILE_NAME_ROOT, fmt, ##__VA_ARGS__)

#endif //FORREST_INCLUDE_FORREST_LOG_H
