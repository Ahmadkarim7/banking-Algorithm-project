#include "AmountSearchTiming.h"
#include "DataGenerator.h"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr
            << "Usage: amount_search_cli "
            << "<dataset-size> <greater|exact> <amount>\n";
        return 1;
    }

    try {
        std::size_t datasetSize = std::stoull(argv[1]);
        std::string condition = argv[2];

        if (datasetSize != 1000 &&
            datasetSize != 10000 &&
            datasetSize != 100000 &&
            datasetSize != 1000000) {
            throw std::invalid_argument("Invalid dataset size");
        }

        if (condition != "greater" && condition != "exact") {
            throw std::invalid_argument("Invalid condition");
        }

        std::string input = argv[3];
        std::size_t parsed = 0;
        double amount = std::stod(input, &parsed);

        if (parsed != input.size() ||
            !std::isfinite(amount) ||
            amount < 0 ||
            amount > 1000000000.0 ||
            std::fabs(amount * 100 -
                std::round(amount * 100)) > 0.00001) {
            throw std::invalid_argument("Invalid dollar amount");
        }

        long long thresholdCents =
            std::llround(amount * 100);

        // Generate reproducible banking transactions.
        auto transactions =
            generateTransactions(datasetSize, 42);

        // Build linked list from the same records.
        DoublyLinkedList linkedList;

        for (const auto& transaction : transactions) {
            linkedList.pushBack(transaction);
        }

        // Measure vector preparation separately.
        auto prepStart =
            std::chrono::steady_clock::now();

        auto sortedVector =
            prepareAmountSearchVector(transactions);

        auto prepEnd =
            std::chrono::steady_clock::now();

        double preparationUs =
            std::chrono::duration<double, std::micro>(
                prepEnd - prepStart
            ).count();

        auto result = measureAmountSearch(
            linkedList,
            sortedVector,
            thresholdCents,
            condition == "greater"
        );

        if (!result.resultsMatch) {
            throw std::runtime_error(
                "Algorithm results do not match"
            );
        }

        double percentage =
            100.0 * result.linearMatches / datasetSize;

        std::cout << std::fixed
                  << std::setprecision(4);

        std::cout << "{\n";
        std::cout << "  \"datasetSize\": "
                  << datasetSize << ",\n";
        std::cout << "  \"condition\": \""
                  << condition << "\",\n";
        std::cout << "  \"amount\": "
                  << amount << ",\n";
        std::cout << "  \"matchingTransactions\": "
                  << result.linearMatches << ",\n";
        std::cout << "  \"percentageMatched\": "
                  << percentage << ",\n";
        std::cout << "  \"linearTimeUs\": "
                  << result.linearTimeUs << ",\n";
        std::cout << "  \"binaryTimeUs\": "
                  << result.vectorTimeUs << ",\n";
        std::cout << "  \"vectorPreparationUs\": "
                  << preparationUs << ",\n";
        std::cout << "  \"resultsMatch\": true\n";
        std::cout << "}\n";

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
