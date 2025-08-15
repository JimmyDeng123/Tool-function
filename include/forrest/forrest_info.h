//
// Created by SISI5 on 2025/8/6.
//

#ifndef FORREST_INCLUDE_FORREST_FORREST_INFO_H
#define FORREST_INCLUDE_FORREST_FORREST_INFO_H

#include <string>
#include "config.h"
#include "yaml-cpp/yaml.h"

namespace forrest {

struct App_Info {
  std::string version;
  std::string date;
  std::string logdir;
  std::string info;
  std::string type;
  std::string builder;

  bool operator ==(const App_Info & value) const{
    return value.version == this->version
      && value.date == this->date
      && value.logdir == this->logdir
      && value.info== this->info
      && value.type == this->type
      && value.builder == this->builder;
  }
};

#define APP_INFO_ALL \
XXX(std::string, version); \
XXX(std::string, date);\
XXX(std::string, logdir);\
XXX(std::string, info);\
XXX(std::string, type);\
XXX(std::string, builder);


template<>
class LexicalCast<std::string, App_Info>{
public:
  std::string operator()(const App_Info & value) {
    YAML::Node node;
#undef XXX
#define XXX(type, name) node[#name] = value.name;
    APP_INFO_ALL
#undef XXX
    return YAML::Dump(node);
  }
};

template<>
class LexicalCast<App_Info, std::string>{
public:
  App_Info operator()(const std::string &value) {
    App_Info res;
    YAML::Node node = YAML::Load(value);
#undef XXX
#define XXX(type, name) if(node[#name]) { res.name = node[#name].as<type>(); }
    APP_INFO_ALL
#undef XXX
    return res;
  }
};


#undef APP_INFO_ALL



}
#endif //FORREST_INCLUDE_FORREST_FORREST_INFO_H
