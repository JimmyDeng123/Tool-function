//
// Created by SISI5 on 2025/7/29.
//

#include "config.h"

namespace forrest {
  namespace config {

    
void PreInitModule() {
//  std::cout << CONFIG_FILE_AND_LINE << std::endl;

}

void init() {

}


  }
}




namespace forrest{


Config *Config::GetInstance() {
  static Config s_config;
  return &s_config;
}

void Config::update(const YAML::Node& node) {

  std::list<std::pair<std::string, YAML::Node>> output;
  ListAllMember("", node, output);
  {
    ConcurrencyTools::ReadLock lock(rw_mutex_);
    for (const auto& [key, val] : output) {
      if (auto it = data_.find(key); it != data_.end()) {
        it->second->fromString(YAML::Dump(val));
      }
    }
  }
}


std::string Config::toString() {

  YAML::Node root;
  {
    ConcurrencyTools::ReadLock lock(rw_mutex_);

    for (const auto &[key, value]: data_) {
      YAML::Node *current_node_ptr = &root;
      const char *head = key.data();
      for (;;) {
        const char *begin = head;
        const char *p = strchr(begin, '.');
        if (!p) {
          (*current_node_ptr)[std::string(head, key.size() + key.data() - head)] = YAML::Load(value->toString());
          break;
        }

        YAML::Node next_node = (*current_node_ptr)[std::string(begin, p - begin)];
        current_node_ptr = &next_node;
        head = p + 1;
      }

    }

  }
  return YAML::Dump(root);
}


bool Config::isValidKey(const std::string& str) {
  return std::all_of(str.begin(), str.end(), [](char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) || ch == '.' || ch == '_';
  });
}


void Config::ListAllMember(const std::string &prefix, const YAML::Node &node, std::list<std::pair<std::string, YAML::Node>> &output) {
  std::string key = prefix;

//    std::transform(key.begin(), key.end(), key.begin(), std::toupper);
  std::transform(key.begin(), key.end(), key.begin(), ::toupper);

  if (!isValidKey(prefix)) {
//    std::cout << "This key is not valid format;  " << key << std::endl;
    return ;
  }

  output.emplace_back(key, node);

  if (node.IsMap()) {
    for (auto it = node.begin(); it != node.end(); ++it) {
      ListAllMember(key.empty()? it->first.Scalar() : key + "." + it->first.Scalar(), it->second, output);
    }
  }
}




}