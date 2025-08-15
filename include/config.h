//
// Created by SISI5 on 2025/7/29.
//

#ifndef FORREST_INCLUDE_CONFIG_H
#define FORREST_INCLUDE_CONFIG_H


#include "forrest/forrest_init.h"
#include "forrest/forrest.h"

#include "forrest_log.h"

///
#include "yaml-cpp/yaml.h"
#include "boost/lexical_cast.hpp"
#include "forrest_tools.h"
#include "forrest_template.h"
#include "singleton.h"
///
#include <vector>
#include <list>
#include <deque>
#include <forward_list>
///
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map> // 若后续支持双值容器，可用

namespace forrest {

INIT_DEL(config)

template<typename T, typename F>
class LexicalCast {
public:
  T operator()(const F &value) {
    return ::boost::lexical_cast<T>(value);
  }
};


#define FORREST_LEXICAL_CAST(template_class,method) \
template<typename T>\
class  LexicalCast<std::string, template_class<T>> {\
public:\
  std::string operator()(const template_class<T> &value) {\
    YAML::Node node;\
    for (const auto &item: value) {\
      node.push_back(   YAML::Load(LexicalCast<std::string, T>()(item)  ) );\
    }\
    return YAML::Dump(node);\
  }\
};\
\
template<typename T>\
class LexicalCast<template_class<T>, std::string> {\
public:\
  template_class<T> operator()(const std::string &value) {\
    template_class<T> res;\
    YAML::Node node = YAML::Load(value);\
\
    for (const auto &item: node) {\
      res.method(LexicalCast<T, std::string>()(YAML::Dump(item)));\
    }\
\
    return res;\
  }\
}

FORREST_LEXICAL_CAST(std::vector, push_back);
FORREST_LEXICAL_CAST(std::deque, push_back);
FORREST_LEXICAL_CAST(std::list, push_back);
FORREST_LEXICAL_CAST(std::forward_list, push_front);

FORREST_LEXICAL_CAST(std::set, insert);
FORREST_LEXICAL_CAST(std::multiset, insert);
FORREST_LEXICAL_CAST(std::unordered_set, insert);
FORREST_LEXICAL_CAST(std::unordered_multiset, insert);

#undef FORREST_LEXICAL_CAST


#define FORREST_LEXICAL_CAST_MAP(template_class) \
template<typename T>\
class LexicalCast<std::string, template_class<std::string, T>> {\
public:\
  std::string operator()(const template_class<std::string, T> &value) {\
    YAML::Node node;\
    for (const auto &item : value) {\
      YAML::Node val_node = YAML::Load(LexicalCast<std::string, T>()(item.second));\
      node[item.first] = val_node;\
    }\
    return YAML::Dump(node);\
  }\
};\
\
template<typename T>\
class LexicalCast<template_class<std::string, T>, std::string> {\
public:\
  template_class<std::string, T> operator()(const std::string &value) {\
    template_class<std::string, T> res;\
    YAML::Node node = YAML::Load(value);\
    for (auto it = node.begin(); it != node.end(); ++it) {         \
      T val = LexicalCast<T, std::string>()(YAML::Dump(it->second));\
      res.insert(std::make_pair(it->first, val));\
    }\
    return res;\
  }\
};

FORREST_LEXICAL_CAST_MAP(std::map)
FORREST_LEXICAL_CAST_MAP(std::unordered_map)
#undef FORREST_LEXICAL_CAST_MAP


template<typename To, typename From>
To forrest_lexical_cast(const From& from) {
  return LexicalCast<To, From>()(from);
}


//// Person to yaml string
//// name:xx
//// number:xx
struct Person{
  std::string name;
  int age{};
};

template<>
class forrest::LexicalCast<std::string, Person> {
public:
  std::string operator()(const Person& value) {
    YAML::Node node;
    node["name"] = value.name;
    node["age"] = value.age;

    return YAML::Dump(node);
  }
};

template<>
class forrest::LexicalCast<Person, std::string> {
public:
  Person operator()(const std::string &value) {
    Person person;
    YAML::Node node = YAML::Load(value);
    if (node["name"].IsDefined()) {
      person.name = node["name"].as<std::string>();
    }
    if (node["age"].IsDefined()) {
      person.age = node["age"].as<int>();
    }

    return person;
  }
};



class ConfigVarBase {
public:
  typedef std::shared_ptr<ConfigVarBase> ptr;
  typedef ConcurrencyTools::RWMutex RWMutexType;

  [[nodiscard]] const std::string &getName() const { return name_; }
  [[nodiscard]] virtual const std::string &getDescript() const = 0;

  [[nodiscard]] virtual std::string toString() = 0;
  virtual void fromString(const std::string &str) = 0;

  [[nodiscard]] virtual const std::type_info& getType() const = 0;

protected:
  ConfigVarBase(std::string name, std::string descript) : name_(std::move(name)), descript_(std::move(descript)) {}

  const std::string name_;
  const std::string descript_;
};


template<typename T>
class ConfigVar : public ConfigVarBase {
public:
  typedef std::shared_ptr<ConfigVar> ptr;

  typedef  std::function<void(const T&, const T&)> CallBackFunc;

  ConfigVar(std::string name, T value, std::string descript) : ConfigVarBase(name, descript), value_(value), info_(descript){
  }


  [[nodiscard]] const std::string &getDescript() const override {
    return info_;
  }

  int addCallBack(CallBackFunc cb) {

    ConcurrencyTools::WriteLock lock(rwmutex_);
    int idx = ++cnt_;
    cbs_[idx] = cb;

    return idx;
  }

  void remove(int idx) {
    ConcurrencyTools::WriteLock lock(rwmutex_);
    cbs_.remove(idx);
  }

  std::string toString() override {
    std::string str;
    try {
      ConcurrencyTools::ReadLock lock(rwmutex_);
      str = LexicalCast<std::string, T>()(value_);
    } catch (  std::exception &ex) {
      MSGERROR("config_modify.txt", "Exception: {}", ex.what());
//      std::cout << "Exception: " << ex.what() << std::endl;
    } catch (...) {
      MSGERROR("config_modify.txt", "Exception!");
//      std::cout << "Exception: happened. " << std::endl;
    }
    return str;
  }

  void fromString(const std::string &str) override {
    try {

      auto value = LexicalCast<T, std::string>()(str);

      if (value == value_)
        return;

      setValue(value, CONFIG_FILE_AND_LINE);

    } catch (std::exception &ex) {
      MSGERROR("config_modify.txt", "Exception: {}", ex.what());
    } catch (...) {
      MSGERROR("config_modify.txt", "Exception!");
    }
  }

  [[nodiscard]] const std::type_info& getType() const override {
    return typeid(T);
  }

  const T &getValue() {
    ConcurrencyTools::ReadLock lock(rwmutex_);
    return value_;
  }

private:
  void setValue(const T &value, const char * detail = "") {

    for (auto && [key, item]: cbs_) {
      item(value_, value);
    }

    ConcurrencyTools::WriteLock lock(rwmutex_);

    info_ = descript_ + ", modify " + detail;
    value_ = value;
  }

private:
  RWMutexType rwmutex_;
  T value_;
  std::string ext_;
  std::string info_;

  int cnt_{};
  std::unordered_map<int, CallBackFunc> cbs_;
};


class FORREST_API Config: public RWContainerWrapper<std::unordered_map, std::string, forrest::ConfigVarBase::ptr>
{
public:

  template<class T>
  ConfigVar<T>::ptr LookUp(const std::string& key_, T default_value, const std::string& descript = "default_no_description") {
    // .d.d.d.d.
    bool rc_key_check = isValidKey(key_);

    if(!rc_key_check) [[unlikely]]{
      LOGERROR("key [{}] format is invalid ][", key_);
      return std::make_shared<ConfigVar<T>>(key_, default_value, descript);
    }

    std::string key = key_;

    std::transform(key.begin(), key.end(), key.begin(), ::toupper);

    auto value =get(key);

    if (value) [[likely]]{
      if (value->getType() == typeid(T)) [[likely]] return std::static_pointer_cast<ConfigVar<T>>(value);
      //// log default_value
//      std::cout << "key :" << key  << " has exist, but Type is different. \n" ;
//      std::cout << "Older descript: " << value->getDescript() << std::endl;
//      std::cout << "Newer descript: " << descript << std::endl;
//      std::cout << "This config is not add into config manager" << std::endl;


      LOGERROR(
          "key: {} has exist, but Type is different. \n"
          "Older descript: {}, type:{}\n"
          "Newer descript: {}, type:{}\n"
          "This config is not add into config manager",
          key,
          value->getDescript(),value->getType().name(),
          descript, typeid(T).name()
          );


      return std::make_shared<ConfigVar<T>>(key, default_value, descript);
    }

    // new a ConfigVar
    auto ConfigItem = std::make_shared<ConfigVar<T>>(key, default_value, descript);
    auto res = putAndCheck(key, ConfigItem);
    return std::static_pointer_cast<ConfigVar<T>>(res);
  }

  void update(const YAML::Node& node);

  std::string toString();


  static Config * GetInstance();

private:
  static bool isValidKey(const std::string& str);

  static void ListAllMember(const std::string &prefix, const YAML::Node &node, std::list<std::pair<std::string, YAML::Node>> &output);

};


}


#define Config_LookUp(type, key, val, descript) \
  forrest::Config::GetInstance()->LookUp<type>(key, val, "Raw info:"  descript CONFIG_FILE_AND_LINE)


#endif //FORREST_INCLUDE_CONFIG_H
