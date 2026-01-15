
#pragma once
#include "db/IDatabase.hpp"
#ifdef OPE_WITH_POSTGRES
#include <libpq-fe.h>
#endif
#include <string>

namespace ope::db {

class PostgresDatabase : public IDatabase {
public:
  explicit PostgresDatabase(const std::string& conninfo);
  ~PostgresDatabase();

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
#ifdef OPE_WITH_POSTGRES
  PGconn* conn_ {nullptr};
#endif
};

} // namespace ope::db
