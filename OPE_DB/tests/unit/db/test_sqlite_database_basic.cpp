
#include <gtest/gtest.h>
#include "db/SQLiteDatabase.hpp"

using namespace ope::db;

TEST(SQLiteBasic, CreateDropRename){
  SQLiteDatabase db(":memory:");
  EXPECT_TRUE(db.createTable("t1", {{"id","INTEGER PRIMARY KEY"},{"name","TEXT"}}));
  auto tabs = db.findTables("t1");
  EXPECT_FALSE(tabs.empty());
  EXPECT_TRUE(db.renameTable("t1","t1_new"));
  EXPECT_TRUE(db.dropTable("t1_new"));
}
