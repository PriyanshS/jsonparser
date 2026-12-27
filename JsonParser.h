#pragma once 
#include <cstddef>
#include "JsonValue.h"
#include <locale>
#include <optional>
#include<string>
#include<string_view>
namespace JsonParser{
  class JsonParser{
    public:
      JsonParser(std::string_view source_code);
      JsonValue parse();
      std::string handle_string();
      JsonValue::Array handle_array();
      JsonValue::Object handle_object();
      double handle_number();  
      std::optional<JsonValue> try_handle_keywords();

    private:
      void whitespace();
      char advance();
      char current();
      bool is_end();
      void consume(char c,std::string_view msg);
      bool try_consume(char c);
    private:
      std:: string p_source_code {};
      size_t p_current {};
  };
}
