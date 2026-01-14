
#include "db.hpp"
#include "user_repository.hpp"
#include <iostream>
#include <cstdlib>

int main() {
    std::string conninfo = std::getenv("PG_CONN") ? std::getenv("PG_CONN") :
        "host=127.0.0.1 port=5432 dbname=postgres user=postgres password=postgres";

    try {
        Db db(conninfo);
        UserRepository repo(db.conn());
        repo.init_schema();

        int id = repo.create("Alice", "alice@example.com");
        std::cout << "Created user with ID: " << id << "\n";

        auto user = repo.get(id);
        if (user) std::cout << "Fetched: " << user->name << " <" << user->email << ">\n";

        repo.update(id, "Alice Smith", "alice.smith@example.com");
        std::cout << "Updated user.\n";

        for (auto& u : repo.list()) {
            std::cout << u.id << ": " << u.name << " <" << u.email << ">\n";
        }

        repo.remove(id);
        std::cout << "Deleted user.\n";

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
