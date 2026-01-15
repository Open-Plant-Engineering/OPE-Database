#include "SQLiteDatabase.hpp"
#include <cassert>
#include <iostream>

int main() {
    SQLiteDatabase db("test.db");
    db.dropTable("users");
    assert(db.createTable("users", {{"id", "INTEGER PRIMARY KEY"}, {"name", "TEXT"}, {"email", "TEXT"}}));
    assert(db.insertRow("users", {{"name", "Bob"}, {"email", "bob@example.com"}}));
    auto rows = db.findRows("users", "name='Bob'");
    assert(!rows.empty());
    std::cout << "All tests passed!";
    return 0;
}
