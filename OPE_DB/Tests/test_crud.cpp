
#include "db.hpp"
#include "user_repository.hpp"
#include <cassert>
#include <iostream>
#include <cstdlib>

int main() {
    std::string conninfo = std::getenv("PG_CONN") ? std::getenv("PG_CONN") :
        "host=127.0.0.1 port=5432 dbname=postgres user=postgres password=postgres";

    try {
        Db db(conninfo);
        UserRepository repo(db.conn());
        repo.init_schema();

        int id = repo.create("TestUser", "test@example.com");
        assert(id > 0);

        auto u = repo.get(id);
        assert(u.has_value());
        assert(u->name == "TestUser");

        repo.update(id, "UpdatedUser", "updated@example.com");
        auto u2 = repo.get(id);
        assert(u2->name == "UpdatedUser");

        auto all = repo.list();
        assert(!all.empty());

        repo.remove(id);
        auto u3 = repo.get(id);
        assert(!u3.has_value());

        std::cout << "[OK] CRUD test passed\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
}
