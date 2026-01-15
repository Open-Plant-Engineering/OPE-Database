
#include <gtest/gtest.h>
#include "db/SQLiteDatabase.hpp"

using namespace ope::db;

TEST(SQLiteBulk, BulkInsert){
  SQLiteDatabase db(":memory:");
  ASSERT_TRUE(db.createTable("items", {{"id","INTEGER PRIMARY KEY"},{"name","TEXT"}}));
  std::vector<std::map<std::string,std::string>> rows;
  for(int i=0;i<100;++i) rows.push_back({{"name","n"+std::to_string(i)}});
  EXPECT_TRUE(db.bulkInsert("items", rows));
  auto all = db.executeQuery("SELECT COUNT(*) FROM items;");
  ASSERT_FALSE(all.empty());
  EXPECT_EQ(all[0][0], "100");
}
