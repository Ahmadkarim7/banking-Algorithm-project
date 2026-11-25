CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I backend/include

APP = banking_dsa
DATA = data/transactions.csv

APP_SRC = $(wildcard backend/src/*.cpp)
CORE_SRC = $(filter-out backend/src/main.cpp,$(APP_SRC))
HEADERS = $(wildcard backend/include/*.h)

TESTS = bank_account_test \
        transaction_test \
        doubly_linked_list_test \
        data_test \
        vector_store_test \
        banking_generator_test \
        algorithms_test

.PHONY: all run test test-transaction test-doubly \
        test-algorithms tests clean

all: $(APP)

$(APP): $(APP_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(APP_SRC) -o $@

bank_account_test: backend/tests/bank_account_test.cpp backend/src/BankAccount.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $< backend/src/BankAccount.cpp -o $@

transaction_test: backend/tests/transaction_test.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $< -o $@

doubly_linked_list_test: backend/tests/doubly_linked_list_test.cpp backend/src/DoublyLinkedList.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $< backend/src/DoublyLinkedList.cpp -o $@

data_test: backend/tests/data_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $< $(CORE_SRC) -o $@

vector_store_test: backend/tests/vector_store_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $< $(CORE_SRC) -o $@

banking_generator_test: backend/tests/banking_generator_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $< $(CORE_SRC) -o $@

algorithms_test: backend/tests/algorithms_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $< $(CORE_SRC) -o $@

run: $(APP)
	./$(APP) $(DATA)

test: bank_account_test
	./bank_account_test

test-transaction: transaction_test
	./transaction_test

test-doubly: doubly_linked_list_test
	./doubly_linked_list_test

test-algorithms: algorithms_test
	./algorithms_test

tests: $(TESTS)
	./bank_account_test
	./transaction_test
	./doubly_linked_list_test
	./data_test
	./vector_store_test
	./banking_generator_test
	./algorithms_test


.PHONY: benchmark

benchmark_test: backend/tests/benchmark_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) -O2 $< $(CORE_SRC) -o $@

benchmark: benchmark_test
	mkdir -p results
	./benchmark_test
clean:
	rm -f $(APP) $(TESTS) benchmark_test