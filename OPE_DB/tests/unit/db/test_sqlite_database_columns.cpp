
#include <gtest/gtest.h>
#include "db/SQLiteDatabase.hpp"

using namespace ope::db;

TEST(SQLiteColumns, AddRemove){
  SQLiteDatabase db(":memory:");
  ASSERT_TRUE(db.createTable("t", {{"id","INTEGER PRIMARY KEY"}}));
  EXPECT_TRUE(db.addColumn("t","name","TEXT"));
  auto cols = db.findColumns("t","name");
  EXPECT_FALSE(cols.empty());
  EXPECT_TRUE(db.removeColumn("t","name"));
  cols = db.findColumns("t","name");
  EXPECT_TRUE(cols.empty());
}
