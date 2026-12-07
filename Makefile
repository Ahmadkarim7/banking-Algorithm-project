CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I backend/include

APP = banking_dsa
DATA = data/transactions.csv

APP_SRC = $(wildcard backend/src/*.cpp)
CORE_SRC = $(filter-out backend/src/main.cpp,$(APP_SRC))
HEADERS = $(wildcard backend/include/*.h)

TESTS = bank_account_test transaction_test doubly_linked_list_test data_test vector_store_test banking_generator_test algorithms_test

.PHONY: all server serve reset-data run test test-transaction test-doubly test-data test-vector test-banking-generator test-algorithms tests benchmark help clean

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

# ---- Web dashboard connected to the C++ backend ----
# make serve           -> builds the server and opens http://localhost:8080
# make serve PORT=8081 -> use a different port
SERVER = banking_server
PORT ?= 8080
SERVER_SRC = $(wildcard backend/server/*.cpp)
SERVER_HEADERS = $(wildcard backend/server/*.h)

$(SERVER): $(SERVER_SRC) $(CORE_SRC) $(HEADERS) $(SERVER_HEADERS)
	$(CXX) $(CXXFLAGS) -O2 -pthread -I backend/server -isystem backend/third_party \
		$(SERVER_SRC) $(CORE_SRC) -o $@

server: $(SERVER)

serve: $(SERVER)
	./$(SERVER) $(DATA) $(PORT) frontend

# Deletes saved deposits/withdrawals/transfers so every customer
# starts again from the default balances. Never touches transactions.csv.
reset-data:
	rm -f data/banking_journal.txt data/banking_activity.csv \
	      data/banking_transactions.csv data/account_balances.csv
	@echo "Saved banking activity removed. Original dataset kept."

test: bank_account_test
	./bank_account_test

test-transaction: transaction_test
	./transaction_test

test-doubly: doubly_linked_list_test
	./doubly_linked_list_test

test-data: data_test
	./data_test

test-vector: vector_store_test
	./vector_store_test

test-banking-generator: banking_generator_test
	./banking_generator_test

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

# Runs five trials on 1K, 10K, 100K, and 1M generated records.
# Prints operation complexities/data fields and writes results/benchmark_results.csv.
# Does not change the existing microsecond (us) timing notation.
benchmark_test: backend/tests/benchmark_test.cpp $(CORE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) -O2 $< $(CORE_SRC) -o $@

benchmark: benchmark_test
	mkdir -p results
	./benchmark_test

help:
	@echo "make tests              Run all seven automated test suites"
	@echo "make test-algorithms    Test Merge/Quick/Heap Sort and Binary Search"
	@echo "make benchmark          Run the full performance benchmark"
	@echo "make serve              Start the dashboard + C++ server at http://localhost:8080"
	@echo "make reset-data         Delete saved banking activity (keeps transactions.csv)"
	@echo "make run DATA=path.csv  Run the banking application with a CSV"
	@echo "make clean              Remove compiled executables (keep CSV/results)"

clean:
	rm -f $(APP) $(SERVER) $(TESTS) benchmark_test
