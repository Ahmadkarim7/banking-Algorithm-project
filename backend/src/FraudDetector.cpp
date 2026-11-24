
#include "FraudDetector.h"

FraudScanResult scanTransactions(
    const std::vector<Transaction>& transactions
) {
    FraudScanResult result;

    // Examine every transaction in the dataset
    for (const Transaction& transaction : transactions) {

        result.transactionsScanned++;

        // Demo rule: Flag transactions of $900 or more
        bool suspicious = (transaction.amount >= 900.0);

        // Actual fraud label from the dataset
        bool actualFraud = transaction.isFraud;

        if (suspicious) {
            result.suspiciousCount++;
        }

        if (actualFraud) {
            result.confirmedFraudCount++;
        }

        // Compare our prediction with the dataset label
        if (suspicious && actualFraud) {
            result.truePositives++;
        }
        else if (suspicious && !actualFraud) {
            result.falsePositives++;
        }
        else if (!suspicious && actualFraud) {
            result.falseNegatives++;
        }
        else {
            result.trueNegatives++;
        }
    }

    return result;
}
