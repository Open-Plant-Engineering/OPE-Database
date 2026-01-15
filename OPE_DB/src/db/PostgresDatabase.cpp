
#include "db/PostgresDatabase.hpp"
using namespace ope::db;

PostgresDatabase::PostgresDatabase(const std::string&){/* TODO: implement with libpq */}
PostgresDatabase::~PostgresDatabase() = default;

bool PostgresDatabase::createTable(const std::string&, const std::map<std::string,std::string>&){return false;}
bool PostgresDatabase::dropTable(const std::string&){return false;}
bool PostgresDatabase::renameTable(const std::string&, const std::string&){return false;}
bool PostgresDatabase::addColumn(const std::string&, const std::string&, const std::string&){return false;}
bool PostgresDatabase::removeColumn(const std::string&, const std::string&){return false;}
bool PostgresDatabase::insertRow(const std::string&, const std::map<std::string,std::string>&){return false;}
bool PostgresDatabase::updateRow(const std::string&, const std::string&, const std::map<std::string,std::string>&){return false;}
bool PostgresDatabase::deleteRow(const std::string&, const std::string&){return false;}
bool PostgresDatabase::bulkInsert(const std::string&, const std::vector<std::map<std::string,std::string>>&){return false;}
std::vector<std::vector<std::string>> PostgresDatabase::executeQuery(const std::string&){return {};}
std::vector<std::string> PostgresDatabase::findTables(const std::string&){return {};}
std::vector<std::string> PostgresDatabase::findColumns(const std::string&, const std::string&){return {};}
std::vector<std::map<std::string,std::string>> PostgresDatabase::findRows(const std::string&, const std::string&){return {};}
