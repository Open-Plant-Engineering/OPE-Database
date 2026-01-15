
#include "db/SQLiteDatabase.hpp"
#include <iostream>

int main(){
  try{
    ope::db::SQLiteDatabase db(":memory:");
  }catch(const std::exception& ex){ 
    std::cerr << "Error: " << ex.what() << " "; 
    return 1; 
  }
  return 0;
}
