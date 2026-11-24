
cmake_minimum_required(VERSION 3.16)

project(BankingDSA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Shared backend implementations
add_library(banking_core
    src/BankAccount.cpp
    src/DoublyLinkedList.cpp
    src/CSVLoader.cpp
    src/FraudDetector.cpp
    src/DataGenerator.cpp
    src/VectorStore.cpp
)

target_include_directories(banking_core PUBLIC include)

# Main banking application
add_executable(banking_dsa src/main.cpp)

target_link_libraries(banking_dsa PRIVATE banking_core)

# Automated backend tests
enable_testing()

add_executable(data_test tests/data_test.cpp)
target_link_libraries(data_test PRIVATE banking_core)
add_test(NAME data_test COMMAND data_test)

add_executable(vector_store_test tests/vector_store_test.cpp)
target_link_libraries(vector_store_test PRIVATE banking_core)
add_test(NAME vector_store_test COMMAND vector_store_test)

add_executable(banking_generator_test
    tests/banking_generator_test.cpp)
target_link_libraries(banking_generator_test PRIVATE banking_core)
add_test(NAME banking_generator_test COMMAND banking_generator_test)

add_executable(doubly_linked_list_test
    tests/doubly_linked_list_test.cpp)
target_link_libraries(doubly_linked_list_test PRIVATE banking_core)
add_test(NAME doubly_linked_list_test COMMAND doubly_linked_list_test)
