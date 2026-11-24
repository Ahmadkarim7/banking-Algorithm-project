const accounts = {
    checking: {
        accountNumber: "0001",
        balanceCents: 245000
    },

    savings: {
        accountNumber: "0002",
        balanceCents: 800000
    }
};


function renderAccounts() {
    // Find the balance elements in our HTML
    const checkingElement = document.getElementById("checking");
    const savingsElement = document.getElementById("savings");

    // Convert cents into formatted dollar amounts
    checkingElement.textContent =
        (accounts.checking.balanceCents / 100).toLocaleString("en-US", {
            style: "currency",
            currency: "USD"
        });

    savingsElement.textContent =
        (accounts.savings.balanceCents / 100).toLocaleString("en-US", {
            style: "currency",
            currency: "USD"
        });
}

// Display account balances when the page loads
renderAccounts();


// Demo-only data until a connection to the C++ backend is designed.

const transactions = [
    {
        id: 1001,
        date: "2026-11-14",
        account: "Checking",
        type: "Deposit",
        amountCents: 120000,
        balanceAfterCents: 251525
    },
    {
        id: 1002,
        date: "2026-11-15",
        account: "Checking",
        type: "Withdrawal",
        amountCents: -6525,
        balanceAfterCents: 245000
    },
    {
        id: 1003,
        date: "2026-11-15",
        account: "Savings",
        type: "Deposit",
        amountCents: 20000,
        balanceAfterCents: 800000
    }
];

let nextTransactionId = 1004;

// Convert integer cents to formatted dollars
function formatMoney(cents) {
    return (cents / 100).toLocaleString("en-US", {
        style: "currency",
        currency: "USD"
    });
}

// Get the current date in YYYY-MM-DD format
function getLocalDate() {
    const today = new Date();

    const year = today.getFullYear();
    const month = String(today.getMonth() + 1).padStart(2, "0");
    const day = String(today.getDate()).padStart(2, "0");

    return `${year}-${month}-${day}`;
}

function showFeedback(message, state) {
    const feedback = document.getElementById("action-feedback");

    feedback.textContent = message;
    feedback.dataset.state = state;
}

// Display transaction history, newest first
let newestFirst = true;
function renderTransactions() {
    const list = document.getElementById("transactions");

    list.replaceChildren();

    //creates a copy of the array in the chosen order without changing the original transactions array.
    const orderedTransactions = newestFirst
    ? [...transactions].reverse()
    : [...transactions];

for (const transaction of orderedTransactions) {
        const row = document.createElement("li");
        const description = document.createElement("span");
        const amount = document.createElement("strong");

        description.textContent =
            `#${transaction.id} | ${transaction.date} | ` +
            `${transaction.account} | ${transaction.type} | ` +
            `Balance: ${formatMoney(transaction.balanceAfterCents)}`;

        const sign = transaction.amountCents >= 0 ? "+" : "-";

        amount.textContent =
            sign + formatMoney(Math.abs(transaction.amountCents));

        row.append(description, amount);
        list.append(row);
    }
}

// Display sample transactions when the page loads
renderTransactions();

function handleDeposit() {
// Get the amount and selected account
const amountInput = document.getElementById("amount");
const accountSelect = document.getElementById("fromAccount");
const feedback = document.getElementById("action-feedback");

const amount = amountInput.value.trim();
const accountType = accountSelect.value;

// Validate that the amount is a valid dollar amount
if (!/^\d+(\.\d{1,2})?$/.test(amount)) {
    showFeedback("Enter a valid amount with up to two decimal places.", "error");
    return;
}

// Convert dollars into integer cents
const amountCents = Math.round(Number(amount) * 100);

if (!Number.isSafeInteger(amountCents) || amountCents <= 0 ||
    !Number.isSafeInteger(accounts[accountType].balanceCents + amountCents)) {
    showFeedback("Enter a valid positive deposit amount.", "error");
    return;
}

    // Add the deposit to the selected account
    accounts[accountType].balanceCents += amountCents;

    // Create a new transaction record
    const newTransaction = {
        id: nextTransactionId++,
        date: getLocalDate(),
        account: accountType === "checking" ? "Checking" : "Savings",
        type: "Deposit",
        amountCents: amountCents,
        balanceAfterCents: accounts[accountType].balanceCents
    };

    // Add transaction to history
    transactions.push(newTransaction);

    // Update dashboard
    renderAccounts();
    renderTransactions();

// Display confirmation
showFeedback(
    `Deposit successful! Added $${(amountCents / 100).toFixed(2)} to ${accountType}.`,
    "success"
);

// Clear the amount field
amountInput.value = "";
}

// Connect the Deposit button to the function
function connectDepositButton() {
    const depositButton = document.getElementById("depositBtn");

    if (depositButton) {
        depositButton.addEventListener("click", handleDeposit);
    } else {
        console.error("Deposit button not found.");
    }
}

// Connect the button when the HTML is ready
if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", connectDepositButton);
} else {
    connectDepositButton();
}

function handleWithdrawal() {
    const amountInput = document.getElementById("amount");
    const accountType = document.getElementById("fromAccount").value;

    const amount = amountInput.value.trim();

    // Reject invalid amounts
    if (!/^\d+(\.\d{1,2})?$/.test(amount)) {
        showFeedback("Enter a valid positive amount.", "error");
        return;
    }

    const amountCents = Math.round(Number(amount) * 100);

    if (!Number.isSafeInteger(amountCents) || amountCents <= 0) {
        showFeedback("Enter a valid positive amount.", "error");
        return;
    }

    // Check available balance
    if (amountCents > accounts[accountType].balanceCents) {
        showFeedback("Insufficient funds.", "error");
        return;
    }

    // Deduct money from the selected account
    accounts[accountType].balanceCents -= amountCents;

    // Create a withdrawal transaction record
    const newTransaction = {
        id: nextTransactionId++,
        date: getLocalDate(),
        account: accountType === "checking" ? "Checking" : "Savings",
        type: "Withdrawal",
        amountCents: -amountCents,
        balanceAfterCents: accounts[accountType].balanceCents
    };

// Add the withdrawal to transaction history
    transactions.push(newTransaction);

    // Update both the account balance and history
    renderAccounts();
    renderTransactions();


  showFeedback(
    `Withdrawal successful! Removed $${(amountCents / 100).toFixed(2)} from ${accountType}.`,
    "success"
);

    amountInput.value = "";
}

// Connect Withdraw button
document.getElementById("withdrawBtn")
    .addEventListener("click", handleWithdrawal);

function handleTransfer() {
    const amountInput = document.getElementById("amount");
    const fromAccount = document.getElementById("fromAccount").value;
    const toAccount = document.getElementById("toAccount").value;

    const amount = amountInput.value.trim();

    // Validate the entered amount
    if (!/^\d+(\.\d{1,2})?$/.test(amount)) {
        feedback.textContent = "Enter a valid positive amount.";
        return;
    }

    const amountCents = Math.round(Number(amount) * 100);

    if (!Number.isSafeInteger(amountCents) || amountCents <= 0) {
        feedback.textContent = "Enter a valid positive amount.";
        return;
    }

    // Validate the accounts
    if (!accounts[fromAccount] || !accounts[toAccount]) {
        feedback.textContent = "Select valid accounts.";
        return;
    }

    // Prevent transfers to the same account
    if (fromAccount === toAccount) {
        feedback.textContent =
            "Choose two different accounts for a transfer.";
        return;
    }

    // Check available funds
    if (amountCents > accounts[fromAccount].balanceCents) {
        feedback.textContent = "Insufficient funds.";
        return;
    }

    // Prevent unsafe integer balances
    if (!Number.isSafeInteger(
        accounts[toAccount].balanceCents + amountCents
    )) {
        feedback.textContent = "Transfer amount is too large.";
        return;
    }


    // Transfer money between the accounts
    accounts[fromAccount].balanceCents -= amountCents;
    accounts[toAccount].balanceCents += amountCents;

    const transactionDate = getLocalDate();

    // Record money leaving the source account
    const transferOut = {
        id: nextTransactionId++,
        date: transactionDate,
        account: fromAccount === "checking" ? "Checking" : "Savings",
        type: "Transfer Out",
        amountCents: -amountCents,
        balanceAfterCents: accounts[fromAccount].balanceCents
    };

    // Record money entering the destination account
    const transferIn = {
        id: nextTransactionId++,
        date: transactionDate,
        account: toAccount === "checking" ? "Checking" : "Savings",
        type: "Transfer In",
        amountCents: amountCents,
        balanceAfterCents: accounts[toAccount].balanceCents
    };

    // Add both records to transaction history
    transactions.push(transferOut, transferIn);

    // Refresh the dashboard
    renderAccounts();
    renderTransactions();


    // Display confirmation
    feedback.textContent =
        `Transfer successful! Moved $${(amountCents / 100).toFixed(2)} from ${fromAccount} to ${toAccount}.`;

    amountInput.value = "";
}

// Connect Transfer button
document.getElementById("transferBtn")
    .addEventListener("click", handleTransfer);

document.getElementById("historyOrderBtn")
    .addEventListener("click", function () {

        // Switch between newest and oldest first
        newestFirst = !newestFirst;

        // Update button text
        this.textContent = newestFirst
            ? "Show oldest first"
            : "Show newest first";

        // Refresh transaction history
        renderTransactions();
    });