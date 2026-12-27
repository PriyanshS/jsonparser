#pragma once 
#include <unordered_map>
#include <variant>
#include<vector>
#include<unordered_map>
#include<string>
namespace JsonParser{
  struct JsonValue{
    using Array=std::vector<JsonValue>;
    using Object=std::unordered_map<std::string , JsonValue>;
    std::variant<std::monostate,double,bool,Object,Array,std::string> value;
  }; 
}
