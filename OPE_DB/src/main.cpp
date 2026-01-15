#include "SQLiteDatabase.hpp"
#include <iostream>

int main() {
    SQLiteDatabase db("test.db");
    db.createTable("users", {{"id", "INTEGER PRIMARY KEY"}, {"name", "TEXT"}, {"email", "TEXT"}});
    db.insertRow("users", {{"name", "Alice"}, {"email", "alice@example.com"}});
    auto rows = db.executeQuery("SELECT * FROM users;");
    for (auto& row : rows) {
        for (auto& col : row) std::cout << col << " ";
        std::cout << "";
    }
    return 0;
}
