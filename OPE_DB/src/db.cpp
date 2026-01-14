
#include "db.hpp"
#include <stdexcept>

Db::Db(const std::string& conninfo) {
    connection_ = PQconnectdb(conninfo.c_str());
    if (PQstatus(connection_) != CONNECTION_OK) {
        throw std::runtime_error(PQerrorMessage(connection_));
    }
}

Db::~Db() {
    if (connection_) PQfinish(connection_);
}

PGconn* Db::conn() {
    return connection_;
}
