#include "SQLiteDatabase.hpp"
#include <stdexcept>
#include <sstream>
#include <iostream>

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

bool SQLiteDatabase::createTable(const std::string& tableName, const std::map<std::string, std::string>& columns) {
    std::ostringstream oss;
    oss << "CREATE TABLE IF NOT EXISTS " << tableName << " (";
    bool first = true;
    for (auto& col : columns) {
        if (!first) oss << ", ";
        oss << col.first << " " << col.second;
        first = false;
    }
    oss << ");";
    return executeNonQuery(oss.str());
}

bool SQLiteDatabase::dropTable(const std::string& tableName) {
    return executeNonQuery("DROP TABLE IF EXISTS " + tableName + ";");
}

bool SQLiteDatabase::renameTable(const std::string& oldName, const std::string& newName) {
    return executeNonQuery("ALTER TABLE " + oldName + " RENAME TO " + newName + ";");
}

bool SQLiteDatabase::addColumn(const std::string& tableName, const std::string& columnName, const std::string& type) {
    return executeNonQuery("ALTER TABLE " + tableName + " ADD COLUMN " + columnName + " " + type + ";");
}

bool SQLiteDatabase::removeColumn(const std::string& tableName, const std::string& columnName) {
    // SQLite does not support DROP COLUMN directly
    return false;
}

bool SQLiteDatabase::insertRow(const std::string& tableName, const std::map<std::string, std::string>& data) {
    std::ostringstream oss;
    oss << "INSERT INTO " << tableName << " (";
    bool first = true;
    for (auto& kv : data) {
        if (!first) oss << ", ";
        oss << kv.first;
        first = false;
    }
    oss << ") VALUES (";
    first = true;
    for (auto& kv : data) {
        if (!first) oss << ", ";
        oss << "'" << kv.second << "'";
        first = false;
    }
    oss << ");";
    return executeNonQuery(oss.str());
}

bool SQLiteDatabase::updateRow(const std::string& tableName, const std::string& condition, const std::map<std::string, std::string>& data) {
    std::ostringstream oss;
    oss << "UPDATE " << tableName << " SET ";
    bool first = true;
    for (auto& kv : data) {
        if (!first) oss << ", ";
        oss << kv.first << "='" << kv.second << "'";
        first = false;
    }
    oss << " WHERE " << condition << ";";
    return executeNonQuery(oss.str());
}

bool SQLiteDatabase::deleteRow(const std::string& tableName, const std::string& condition) {
    return executeNonQuery("DELETE FROM " + tableName + " WHERE " + condition + ";");
}

bool SQLiteDatabase::bulkInsert(const std::string& tableName, const std::vector<std::map<std::string, std::string>>& rows) {
    for (auto& row : rows) {
        if (!insertRow(tableName, row)) return false;
    }
    return true;
}

std::vector<std::vector<std::string>> SQLiteDatabase::executeQuery(const std::string& sql) {
    std::vector<std::vector<std::string>> result;
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }
    int cols = sqlite3_column_count(stmt);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::vector<std::string> row;
        for (int i = 0; i < cols; ++i) {
            const char* val = (const char*)sqlite3_column_text(stmt, i);
            row.push_back(val ? val : "NULL");
        }
        result.push_back(row);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<std::string> SQLiteDatabase::findTables(const std::string& pattern) {
    std::vector<std::string> tables;
    auto rows = executeQuery("SELECT name FROM sqlite_master WHERE type='table' AND name LIKE '%" + pattern + "%';");
    for (auto& r : rows) tables.push_back(r[0]);
    return tables;
}

std::vector<std::string> SQLiteDatabase::findColumns(const std::string& tableName, const std::string& pattern) {
    std::vector<std::string> columns;
    auto rows = executeQuery("PRAGMA table_info(" + tableName + ");");
    for (auto& r : rows) {
        if (r[1].find(pattern) != std::string::npos) columns.push_back(r[1]);
    }
    return columns;
}

std::vector<std::map<std::string, std::string>> SQLiteDatabase::findRows(const std::string& tableName, const std::string& condition) {
    std::vector<std::map<std::string, std::string>> rows;
    auto result = executeQuery("SELECT * FROM " + tableName + " WHERE " + condition + ";");
    auto colInfo = executeQuery("PRAGMA table_info(" + tableName + ");");
    std::vector<std::string> colNames;
    for (auto& r : colInfo) colNames.push_back(r[1]);
    for (auto& r : result) {
        std::map<std::string, std::string> rowMap;
        for (size_t i = 0; i < r.size(); ++i) rowMap[colNames[i]] = r[i];
        rows.push_back(rowMap);
    }
    return rows;
}
