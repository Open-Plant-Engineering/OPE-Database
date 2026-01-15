cmake_minimum_required(VERSION 3.15)
project(OPE_DB)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PostgreSQL REQUIRED)
find_package(SQLite3 REQUIRED)

add_library(OPE_DB_lib STATIC
    src/db.cpp
    src/user.cpp
    src/user_repository.cpp
    src/SQLiteDatabase.cpp
)

target_include_directories(OPE_DB_lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# target_include_directories for library
target_include_directories(OPE_DB_lib PRIVATE 
    ${PostgreSQL_INCLUDE_DIRS}
    ${SQLite3_INCLUDE_DIRS})

# target_link_libraries for library
target_link_libraries(OPE_DB_lib PRIVATE
    ${PostgreSQL_LIBRARIES}
    ${SQLite3_LIBRARIES}
    PostgreSQL::PostgreSQL
    SQLite::SQLite3
)

add_executable(OPE_DB src/main.cpp)

target_include_directories(OPE_DB PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(OPE_DB PRIVATE OPE_DB_lib)

# for Testing
enable_testing()
add_subdirectory(Tests)
