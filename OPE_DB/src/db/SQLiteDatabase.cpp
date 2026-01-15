
#include "db/SQLiteDatabase.hpp"
#include <stdexcept>
#include <sstream>
#include <unordered_map>

using namespace ope::db;

SQLiteDatabase::SQLiteDatabase(const std::string& dbPath) {
  if (sqlite3_open(dbPath.c_str(), &db_) != SQLITE_OK) {
    throw std::runtime_error("Failed to open SQLite DB");
  }
}

SQLiteDatabase::~SQLiteDatabase() {
  if (db_) sqlite3_close(db_);
}

bool SQLiteDatabase::executeNonQuery(const std::string& sql) {
  char* errMsg = nullptr;
  int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);
  if (rc != SQLITE_OK) {
    if (errMsg) sqlite3_free(errMsg);
    return false;
  }
  return true;
}

std::string SQLiteDatabase::join(const std::vector<std::string>& parts, const char* sep) {
  std::ostringstream oss;
  for (size_t i=0;i<parts.size();++i) { if (i) oss << sep; oss << parts[i]; }
  return oss.str();
}

bool SQLiteDatabase::createTable(const std::string& tableName, const std::map<std::string, std::string>& columns) {
  std::vector<std::string> defs;
  defs.reserve(columns.size());
  for (auto& kv : columns) { defs.push_back(kv.first + " " + kv.second); }
  std::ostringstream oss; oss << "CREATE TABLE IF NOT EXISTS " << tableName << " (" << join(defs, ", ") << ");";
  return executeNonQuery(oss.str());
}

bool SQLiteDatabase::dropTable(const std::string& tableName) {
  return executeNonQuery("DROP TABLE IF EXISTS "+tableName+";");
}

bool SQLiteDatabase::renameTable(const std::string& oldName, const std::string& newName) {
  return executeNonQuery("ALTER TABLE "+oldName+" RENAME TO "+newName+";");
}

bool SQLiteDatabase::addColumn(const std::string& tableName, const std::string& columnName, const std::string& type) {
  return executeNonQuery("ALTER TABLE "+tableName+" ADD COLUMN "+columnName+" "+type+";");
}

bool SQLiteDatabase::removeColumn(const std::string& tableName, const std::string& columnName) {
  // Emulate DROP COLUMN: create new table, copy, drop old, rename
  // 1) Get current columns
  auto colsInfo = executeQuery("PRAGMA table_info("+tableName+");");
  std::vector<std::string> cols; cols.reserve(colsInfo.size());
  for (auto& r : colsInfo) { if (r.size()>=2 && r[1] != columnName) cols.push_back(r[1]); }
  if (cols.empty()) return false;
  std::string temp = tableName+"_tmp_dropcol";
  // 2) Build CREATE for temp using existing types
  // Retrieve name,type from pragma
  std::vector<std::string> defs; defs.reserve(cols.size());
  for (auto& r : colsInfo) { if (r.size()>=3 && r[1] != columnName) defs.push_back(r[1]+" "+r[2]); }
  if (!dropTable(temp)) { /* ignore in case not exist */ }
  if (!createTable(temp, {})) { /* we will inject defs manually*/ }
  // manual create
  std::ostringstream cr; cr << "CREATE TABLE "<<temp<<" ("<<join(defs, ", ")<<");"; if(!executeNonQuery(cr.str())) return false;
  // 3) Copy data
  std::ostringstream cp; cp << "INSERT INTO "<<temp<<" ("<<join(cols, ", ")<<") SELECT "<<join(cols, ", ")<<" FROM "<<tableName<<";";
  if (!executeNonQuery(cp.str())) return false;
  // 4) Drop old and rename
  if (!dropTable(tableName)) return false;
  return renameTable(temp, tableName);
}

bool SQLiteDatabase::insertRow(const std::string& tableName, const std::map<std::string, std::string>& data) {
  if (data.empty()) return false;
  std::vector<std::string> cols; cols.reserve(data.size());
  for (auto& kv : data) cols.push_back(kv.first);
  std::ostringstream oss; oss << "INSERT INTO "<<tableName<<" ("<<join(cols, ", ")<<") VALUES (";
  for (size_t i=0;i<cols.size();++i) { if (i) oss << ","; oss << "?"; }
  oss << ");";
  sqlite3_stmt* stmt=nullptr; if (sqlite3_prepare_v2(db_, oss.str().c_str(), -1, &stmt, nullptr)!=SQLITE_OK) return false;
  int idx=1; for (auto& c : cols) { sqlite3_bind_text(stmt, idx++, data.at(c).c_str(), -1, SQLITE_TRANSIENT); }
  int rc = sqlite3_step(stmt); sqlite3_finalize(stmt);
  return rc==SQLITE_DONE;
}

bool SQLiteDatabase::updateRow(const std::string& tableName, const std::string& condition,
                               const std::map<std::string, std::string>& data) {
  if (data.empty()) return false;
  std::vector<std::string> sets; sets.reserve(data.size());
  for (auto& kv : data) sets.push_back(kv.first+"=?");
  std::ostringstream oss; oss << "UPDATE "<<tableName<<" SET "<<join(sets, ", ")<<" WHERE "<<condition<<";";
  sqlite3_stmt* stmt=nullptr; if (sqlite3_prepare_v2(db_, oss.str().c_str(), -1, &stmt, nullptr)!=SQLITE_OK) return false;
  int idx=1; for (auto& kv : data) { sqlite3_bind_text(stmt, idx++, kv.second.c_str(), -1, SQLITE_TRANSIENT); }
  int rc = sqlite3_step(stmt); sqlite3_finalize(stmt);
  return rc==SQLITE_DONE || rc==SQLITE_ROW; // SQLITE_DONE expected
}

bool SQLiteDatabase::deleteRow(const std::string& tableName, const std::string& condition) {
  std::string sql = "DELETE FROM "+tableName+" WHERE "+condition+";";
  return executeNonQuery(sql);
}

bool SQLiteDatabase::bulkInsert(const std::string& tableName,
                                const std::vector<std::map<std::string, std::string>>& rows) {
  if (rows.empty()) return true;
  if (!executeNonQuery("BEGIN IMMEDIATE;")) return false;
  for (auto& r : rows) { if (!insertRow(tableName, r)) { executeNonQuery("ROLLBACK;"); return false; } }
  return executeNonQuery("COMMIT;");
}

std::vector<std::vector<std::string>> SQLiteDatabase::executeQuery(const std::string& sql) {
  std::vector<std::vector<std::string>> result;
  sqlite3_stmt* stmt=nullptr;
  if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr)!=SQLITE_OK) { return result; }
  int cols = sqlite3_column_count(stmt);
  while (sqlite3_step(stmt)==SQLITE_ROW) {
    std::vector<std::string> row; row.reserve(cols);
    for (int i=0;i<cols;++i) {
      const unsigned char* txt = sqlite3_column_text(stmt, i);
      row.push_back(txt ? reinterpret_cast<const char*>(txt) : "");
    }
    result.push_back(std::move(row));
  }
  sqlite3_finalize(stmt);
  return result;
}

std::vector<std::string> SQLiteDatabase::findTables(const std::string& pattern) {
  std::vector<std::string> out;
  auto rs = executeQuery("SELECT name FROM sqlite_master WHERE type='table' AND name LIKE '%"+pattern+"%';");
  for (auto& r : rs) if(!r.empty()) out.push_back(r[0]);
  return out;
}

std::vector<std::string> SQLiteDatabase::findColumns(const std::string& tableName, const std::string& pattern) {
  std::vector<std::string> out;
  auto rs = executeQuery("PRAGMA table_info("+tableName+");");
  for (auto& r : rs) { if (r.size()>=2) { if (r[1].find(pattern)!=std::string::npos) out.push_back(r[1]); } }
  return out;
}

std::vector<std::map<std::string, std::string>> SQLiteDatabase::findRows(const std::string& tableName,
                                                                         const std::string& condition) {
  std::vector<std::map<std::string, std::string>> out;
  auto colInfo = executeQuery("PRAGMA table_info("+tableName+");");
  std::vector<std::string> cols; cols.reserve(colInfo.size());
  for (auto& r : colInfo) if (r.size()>=2) cols.push_back(r[1]);
  auto rs = executeQuery("SELECT * FROM "+tableName+" WHERE "+condition+";");
  for (auto& row : rs) {
    std::map<std::string, std::string> m;
    for (size_t i=0;i<row.size() && i<cols.size();++i) m[cols[i]] = row[i];
    out.push_back(std::move(m));
  }
  return out;
}
