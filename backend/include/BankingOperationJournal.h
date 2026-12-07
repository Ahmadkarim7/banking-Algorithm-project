
#pragma once

#include "BankingRecordBuilder.h"

#include <string>
#include <vector>

// Store one complete banking operation in a journal.
//
// A deposit or withdrawal contains one record.
// A transfer contains two linked records.
//
// The journal will be used as the authoritative
// source for restoring banking activity.
bool appendBankingOperationJournal(
    const std::vector<BankingSavedRecords>& records,
    const std::string& filename
);
