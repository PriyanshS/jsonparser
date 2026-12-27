//implementation of jsonparser header
#include "JsonParser.h"
#include "JsonValue.h"
#include <cctype>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <variant>
namespace JsonParser{
  JsonParser::JsonParser(std::string_view source_code): p_source_code(source_code){};
  JsonValue JsonParser::parse(){
    whitespace();
    char c=p_source_code[p_current];
    switch(c){
      case '{':
        return JsonValue{handle_object()};
        break;
      case '[':
        return JsonValue{handle_array()};
        break;
      case '"':
        return JsonValue{handle_string()};
        break;
      default:{
                if(std::isdigit(c)){
                 return JsonValue{ handle_number()};
                }else if(auto kw{try_handle_keywords()};kw.has_value()){
                  return *kw;
                }else{
                  throw std::runtime_error("invalid expression");
                }
              }
    }
    return JsonValue{std::monostate()};
  }
  std::optional<JsonValue> JsonParser::try_handle_keywords(){
    std::unordered_map<std::string ,JsonValue> keyword_map{
      { "true",JsonValue{true}},
      {"false",JsonValue{false}},
      {"null",JsonValue{std::monostate{}}
    }
    };
    for(const auto &[kw,value]:keyword_map){
      auto end{p_current+=kw.length()};
      if(end>p_source_code.size()){
        continue;
      }
      p_current+=kw.length();
      return value;
    }
    return std::nullopt;
  }
  double JsonParser::handle_number(){
    size_t start=p_current;
    while(std::isdigit(current()) && is_end()){
      advance();
    }
    if(try_consume('.')){
      while(std::isdigit(current())&& is_end()){
        advance();
      }
    }
    size_t end=p_current;
    return std::stod(p_source_code.substr(start,end-start));
  }
  JsonValue::Array JsonParser:: handle_array(){
    JsonValue::Array output{};
    consume('[',"expected opening sq bracket");
    while(!try_consume(']')){
      whitespace();
      auto value{parse()};
      whitespace();
      output.push_back(value);
      if(is_end()||try_consume(',')){
        throw std::runtime_error("incomplete array");
      }
    }
    consume(']',"expected closing sq bracket");
    return output;
  }
  JsonValue::Object JsonParser::handle_object(){
    JsonValue::Object output{};
    consume('{',"expected opening braces");
    while(!try_consume('}')){
      whitespace();
      auto key{handle_string()};
      whitespace();
      consume(':',"expected semicolon");
      whitespace();
      auto value{parse()};
      whitespace();
      output.insert({key,value});
      if(is_end()||try_consume(',')){
        consume('}',"expected closing braces");
        break;
      }
    }
        return output;
  }
  std::string JsonParser::handle_string(){
    consume('"',"expected opening quotes");
    size_t start=p_current;
    while(current()!='"'){
      advance();
      if(is_end()||current()=='\n'){
        throw std::runtime_error("string not closed");
      }
    }
    size_t end=p_current;
    auto substr=p_source_code.substr(start,end);
    return substr;
  }
  void JsonParser::consume(char c, std::string_view msg){
    if(current()!=c){
      throw std::runtime_error(msg.data());
    }
  }
  bool JsonParser::try_consume(char c){
    if(current()!=c){
      return false;
    }
    advance();
    return true;
  }
  void JsonParser:: whitespace(){
    while(std::isspace(advance())) {
    }
  }
  char JsonParser:: current(){
    if(is_end()){
      return '\0';
    }
    return p_source_code[p_current];
  }
  char JsonParser:: advance(){
    if(is_end()){
      return '\0';
    }
    return p_source_code[p_current++];
  }
  bool JsonParser:: is_end(){
    return p_current>p_source_code.size();
  }
}
 
