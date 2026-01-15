
#pragma once
#include "db/IDatabase.hpp"
#include <sqlite3.h>
#include <memory>

namespace ope::db {

class SQLiteDatabase : public IDatabase {
public:
  explicit SQLiteDatabase(const std::string& dbPath);
  ~SQLiteDatabase();

  bool createTable(const std::string& tableName,
                   const std::map<std::string, std::string>& columns) override;
  bool dropTable(const std::string& tableName) override;
  bool renameTable(const std::string& oldName, const std::string& newName) override;

  bool addColumn(const std::string& tableName, const std::string& columnName, const std::string& type) override;
  bool removeColumn(const std::string& tableName, const std::string& columnName) override;

  bool insertRow(const std::string& tableName, const std::map<std::string, std::string>& data) override;
  bool updateRow(const std::string& tableName, const std::string& condition,
                 const std::map<std::string, std::string>& data) override;
  bool deleteRow(const std::string& tableName, const std::string& condition) override;

  bool bulkInsert(const std::string& tableName,
                  const std::vector<std::map<std::string, std::string>>& rows) override;

  std::vector<std::vector<std::string>> executeQuery(const std::string& sql) override;

  std::vector<std::string> findTables(const std::string& pattern) override;
  std::vector<std::string> findColumns(const std::string& tableName, const std::string& pattern) override;
  std::vector<std::map<std::string, std::string>> findRows(const std::string& tableName,
                                                           const std::string& condition) override;

private:
  sqlite3* db_ {nullptr};

  bool executeNonQuery(const std::string& sql);
  static std::string join(const std::vector<std::string>& parts, const char* sep);
};

} // namespace ope::db
