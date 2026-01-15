
#pragma once
#include <string>
#include <vector>
#include <map>
#include <optional>

namespace ope::db {

class IDatabase {
public:
  virtual ~IDatabase() = default;

  // Table CRUD
  virtual bool createTable(const std::string& tableName,
                           const std::map<std::string, std::string>& columns) = 0;
  virtual bool dropTable(const std::string& tableName) = 0;
  virtual bool renameTable(const std::string& oldName, const std::string& newName) = 0;

  // Column CRUD
  virtual bool addColumn(const std::string& tableName, const std::string& columnName, const std::string& type) = 0;
  virtual bool removeColumn(const std::string& tableName, const std::string& columnName) = 0;

  // Row CRUD
  virtual bool insertRow(const std::string& tableName, const std::map<std::string, std::string>& data) = 0;
  virtual bool updateRow(const std::string& tableName, const std::string& condition,
                         const std::map<std::string, std::string>& data) = 0;
  virtual bool deleteRow(const std::string& tableName, const std::string& condition) = 0;

  // Bulk ops
  virtual bool bulkInsert(const std::string& tableName,
                          const std::vector<std::map<std::string, std::string>>& rows) = 0;

  // Direct SQL
  virtual std::vector<std::vector<std::string>> executeQuery(const std::string& sql) = 0;

  // Search
  virtual std::vector<std::string> findTables(const std::string& pattern) = 0;
  virtual std::vector<std::string> findColumns(const std::string& tableName, const std::string& pattern) = 0;
  virtual std::vector<std::map<std::string, std::string>> findRows(const std::string& tableName,
                                                                   const std::string& condition) = 0;
};

} // namespace ope::db
