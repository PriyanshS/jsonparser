#include "JsonParser.h"
#include<fstream>
#include<iostream>
int main(){
  std::fstream file("./example.json");
  std:: string content {};
  std:: string line {};
  while(std::getline(file,line)){
    content+=line+'\n';
  }
 std::cout<<content;
JsonParser::JsonParser json_parser{content};
json_parser.parse(); 
return 0;
}
