
#include <gtest/gtest.h>
#include "db/SQLiteDatabase.hpp"

using namespace ope::db;

TEST(SQLiteSearch, TablesAndColumnsAndRows){
  SQLiteDatabase db(":memory:");
  ASSERT_TRUE(db.createTable("users", {{"id","INTEGER PRIMARY KEY"},{"name","TEXT"}}));
  ASSERT_TRUE(db.insertRow("users", {{"name","Alice"}}));
  ASSERT_TRUE(db.insertRow("users", {{"name","Alicia"}}));
  auto tables = db.findTables("user");
  EXPECT_FALSE(tables.empty());
  auto cols = db.findColumns("users","name");
  EXPECT_FALSE(cols.empty());
  auto rows = db.findRows("users","name LIKE 'Ali%'");
  EXPECT_GE(rows.size(), 2);
}
