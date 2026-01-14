
#pragma once
#include <libpq-fe.h>
#include <string>

class Db {
public:
    explicit Db(const std::string& conninfo);
    ~Db();

    PGconn* conn();

private:
    PGconn* connection_;
};
