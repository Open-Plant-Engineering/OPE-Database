add_executable(SQLiteDatabase_Test
    SQLiteDatabase_Test.cpp
)

target_include_directories(SQLiteDatabase_Test PRIVATE ../include)
target_link_libraries(SQLiteDatabase_Test PRIVATE OPE_DB_lib gtest_main)

include(GoogleTest)
gtest_discover_tests(SQLiteDatabase_Test)