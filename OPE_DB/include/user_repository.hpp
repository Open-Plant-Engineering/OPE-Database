
#pragma once
#include <vector>
#include <optional>
#include "user.hpp"
#include <libpq-fe.h>

class UserRepository {
public:
    explicit UserRepository(PGconn* conn);

    void init_schema();
    int create(const std::string& name, const std::string& email);
    std::optional<User> get(int id);
    std::vector<User> list();
    bool update(int id, const std::string& name, const std::string& email);
    bool remove(int id);

private:
    PGconn* conn_;
};
