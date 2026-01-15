
#include <gtest/gtest.h>
#include "db/SQLiteDatabase.hpp"

using namespace ope::db;

TEST(SQLiteRows, InsertUpdateDelete){
  SQLiteDatabase db(":memory:");
  ASSERT_TRUE(db.createTable("users", {{"id","INTEGER PRIMARY KEY"},{"name","TEXT"},{"email","TEXT"}}));
  EXPECT_TRUE(db.insertRow("users", {{"name","Bob"},{"email","bob@example.com"}}));
  auto rows = db.findRows("users","name='Bob'");
  ASSERT_EQ(rows.size(),1);
  EXPECT_EQ(rows[0]["email"], "bob@example.com");
  EXPECT_TRUE(db.updateRow("users","name='Bob'", {{"email","new@ex.com"}}));
  rows = db.findRows("users","name='Bob'");
  EXPECT_EQ(rows[0]["email"], "new@ex.com");
  EXPECT_TRUE(db.deleteRow("users","name='Bob'"));
  rows = db.findRows("users","name='Bob'");
  EXPECT_TRUE(rows.empty());
}
