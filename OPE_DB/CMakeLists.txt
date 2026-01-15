
cmake_minimum_required(VERSION 3.20)
project(OPE_DB LANGUAGES CXX)

option(WITH_POSTGRES "Build PostgreSQL backend" OFF)

# Dependencies via vcpkg manifest
find_package(SQLite3 REQUIRED)
if (WITH_POSTGRES)
  find_package(PostgreSQL REQUIRED)
endif()

# Library
add_library(OPE_DB_lib
  src/db/SQLiteDatabase.cpp
)

if (WITH_POSTGRES)
  target_sources(OPE_DB_lib PRIVATE src/db/PostgresDatabase.cpp)
endif()

# Public headers
target_include_directories(OPE_DB_lib
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link deps
target_link_libraries(OPE_DB_lib
  PUBLIC
    SQLite::SQLite3
)
if (WITH_POSTGRES)
  target_link_libraries(OPE_DB_lib PUBLIC PostgreSQL::PostgreSQL)
endif()

# Demo executable
add_executable(OPE_DB_demo src/main.cpp)
target_link_libraries(OPE_DB_demo PRIVATE OPE_DB_lib)

# Tests
if (BUILD_TESTING)
  add_subdirectory(tests)
endif()
