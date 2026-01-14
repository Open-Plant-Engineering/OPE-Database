
#include "user_repository.hpp"
#include <stdexcept>
#include <iostream>

UserRepository::UserRepository(PGconn* conn) : conn_(conn) {}

void UserRepository::init_schema() {
    const char* sql = R"SQL(
        CREATE TABLE IF NOT EXISTS users (
            id SERIAL PRIMARY KEY,
            name TEXT NOT NULL,
            email TEXT UNIQUE NOT NULL
        )
    )SQL";
    PGresult* res = PQexec(conn_, sql);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        throw std::runtime_error(PQerrorMessage(conn_));
    }
    PQclear(res);
}

int UserRepository::create(const std::string& name, const std::string& email) {
    const char* params[2] = { name.c_str(), email.c_str() };
    PGresult* res = PQexecParams(conn_,
        "INSERT INTO users(name,email) VALUES($1,$2) RETURNING id",
        2, nullptr, params, nullptr, nullptr, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQerrorMessage(conn_));
    }
    int id = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return id;
}

std::optional<User> UserRepository::get(int id) {
    const char* params[1];
    std::string id_str = std::to_string(id);
    params[0] = id_str.c_str();

    PGresult* res = PQexecParams(conn_,
        "SELECT id,name,email FROM users WHERE id=$1",
        1, nullptr, params, nullptr, nullptr, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        PQclear(res);
        return std::nullopt;
    }

    if (PQntuples(res) == 0) {
        PQclear(res);
        return std::nullopt;
    }

    User u;
    u.id = std::stoi(PQgetvalue(res, 0, 0));
    u.name = PQgetvalue(res, 0, 1);
    u.email = PQgetvalue(res, 0, 2);
    PQclear(res);
    return u;
}

std::vector<User> UserRepository::list() {
    PGresult* res = PQexec(conn_, "SELECT id,name,email FROM users ORDER BY id");
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQerrorMessage(conn_));
    }

    std::vector<User> users;
    int rows = PQntuples(res);
    for (int i = 0; i < rows; ++i) {
        User u;
        u.id = std::stoi(PQgetvalue(res, i, 0));
        u.name = PQgetvalue(res, i, 1);
        u.email = PQgetvalue(res, i, 2);
        users.push_back(u);
    }
    PQclear(res);
    return users;
}

bool UserRepository::update(int id, const std::string& name, const std::string& email) {
    const char* params[3] = { name.c_str(), email.c_str(), std::to_string(id).c_str() };
    PGresult* res = PQexecParams(conn_,
        "UPDATE users SET name=$1,email=$2 WHERE id=$3",
        3, nullptr, params, nullptr, nullptr, 0);

    bool ok = PQresultStatus(res) == PGRES_COMMAND_OK;
    PQclear(res);
    return ok;
}

bool UserRepository::remove(int id) {
    const char* params[1] = { std::to_string(id).c_str() };
    PGresult* res = PQexecParams(conn_,
        "DELETE FROM users WHERE id=$1",
        1, nullptr, params, nullptr, nullptr, 0);

    bool ok = PQresultStatus(res) == PGRES_COMMAND_OK;
    PQclear(res);
    return ok;
}
