// Banking tab: customer access, balances, deposits, withdrawals,
// transfers and history. All data comes from the C++ server (see api.js).

// ---------- shared formatting helpers (also used by search-lab.js) ----------

// Convert integer cents to formatted dollars, e.g. 245000 -> "$2,450.00"
function formatMoney(cents) {
    return (cents / 100).toLocaleString("en-US", {
        style: "currency",
        currency: "USD"
    });
}

// "+$12.00" / "-$12.00"
function formatSignedMoney(cents) {
    return (cents >= 0 ? "+" : "-") + formatMoney(Math.abs(cents));
}

// 1234.5678 -> "1,234.5678 µs"
function formatMicroseconds(us) {
    return Number(us).toLocaleString("en-US", {
        minimumFractionDigits: 4,
        maximumFractionDigits: 4
    }) + " µs";
}

// "2026-12-07T03:47:04" or "2023-05-06T00:00:00.000+02:00" -> "2026-12-07 03:47"
function formatTimestamp(timestamp) {
    const [date, time = ""] = timestamp.split("T");
    const clock = time.slice(0, 5);
    return clock && clock !== "00:00" ? `${date} ${clock}` : date;
}

function accountName(accountType) {
    return accountType === "checking" ? "Checking" : "Savings";
}

// Same rule the server uses: positive dollars, up to two decimals.
function isValidAmount(text) {
    return /^\d+(\.\d{1,2})?$/.test(text) && Number(text) > 0;
}

// ---------- page state ----------

let currentCustomer = null;  // last customer object returned by the server
let newestFirst = true;      // history order

const el = id => document.getElementById(id);

function showMessage(elementId, message, state) {
    const element = el(elementId);
    element.textContent = message;
    element.dataset.state = state || "";
}

function setButtonsDisabled(ids, disabled) {
    for (const id of ids) {
        el(id).disabled = disabled;
    }
}

// ---------- rendering ----------

function renderAccounts(customer) {
    const { checking, savings } = customer.accounts;

    el("checking").textContent = formatMoney(checking.balanceCents);
    el("savings").textContent = formatMoney(savings.balanceCents);
    el("checking-number").textContent = `Account ${checking.accountNumber}`;
    el("savings-number").textContent = `Account ${savings.accountNumber}`;
    el("customer-heading").textContent =
        `Account overview · Customer #${customer.customerId}`;
}

function renderTransactions(customer) {
    const list = el("transactions");
    list.replaceChildren();

    const activity = newestFirst
        ? [...customer.activity].reverse()
        : customer.activity;

    if (activity.length === 0) {
        const empty = document.createElement("li");
        empty.className = "empty";
        empty.textContent =
            "No deposits, withdrawals or transfers yet for this customer.";
        list.append(empty);
        return;
    }

    for (const transaction of activity) {
        const row = document.createElement("li");
        const description = document.createElement("span");
        const amount = document.createElement("strong");

        description.textContent =
            `#${transaction.id} | ${formatTimestamp(transaction.timestamp)} | ` +
            `${accountName(transaction.account)} | ${transaction.action} | ` +
            `Balance: ${formatMoney(transaction.balanceAfterCents)}`;

        amount.textContent = formatSignedMoney(transaction.amountCents);
        amount.className = transaction.amountCents >= 0 ? "positive" : "negative";

        row.append(description, amount);
        list.append(row);
    }
}

function renderDatasetTransactions(customer) {
    const list = el("dataset-transactions");
    list.replaceChildren();

    el("dataset-transactions-summary").textContent =
        customer.datasetTransactionCount === 0
            ? "This customer has no card transactions in the dataset."
            : `Showing the ${customer.datasetTransactions.length} most recent of ` +
              `${customer.datasetTransactionCount.toLocaleString("en-US")} ` +
              "card transactions from transactions.csv (read only).";

    for (const transaction of customer.datasetTransactions) {
        const row = document.createElement("li");
        const description = document.createElement("span");
        const amount = document.createElement("strong");

        description.textContent =
            `#${transaction.id} | ${formatTimestamp(transaction.timestamp)} | ` +
            transaction.category;

        if (transaction.isFraud) {
            const flag = document.createElement("span");
            flag.className = "fraud-flag";
            flag.textContent = "Fraud in dataset";
            description.append(" ", flag);
        }

        amount.textContent = formatMoney(transaction.amountCents);

        row.append(description, amount);
        list.append(row);
    }
}

function renderCustomerSearch(search) {
    if (!search) {
        return;
    }

    el("customer-linear-time").textContent = formatMicroseconds(search.linearUs);
    el("customer-binary-time").textContent = formatMicroseconds(search.vectorUs);
    el("customer-search-status").textContent =
        `Searched ${search.listSize.toLocaleString("en-US")} transactions. ` +
        `Averages of ${search.linearRuns} linear and ` +
        `${search.vectorRuns} binary searches.` +
        (search.resultsMatch ? "" : " Warning: the two searches disagreed.");
}

function renderCustomer(customer) {
    currentCustomer = customer;
    renderAccounts(customer);
    renderTransactions(customer);
    renderDatasetTransactions(customer);
    el("customer-account-content").hidden = false;
}

// ---------- customer access ----------

async function handleCustomerAccess() {
    const raw = el("customerId").value.trim();

    if (!/^[1-9][0-9]*$/.test(raw) || !Number.isSafeInteger(Number(raw))) {
        showMessage("customer-feedback",
            "Enter a positive whole-number customer ID.", "error");
        return;
    }

    setButtonsDisabled(["accessCustomerBtn"], true);
    showMessage("customer-feedback", "Searching with C++...", "loading");
    el("customer-search-status").textContent = "Measuring search times...";

    try {
        const data = await BankingApi.getCustomer(raw);

        renderCustomer(data.customer);
        renderCustomerSearch(data.search);
        showMessage("customer-feedback",
            `Customer #${raw} found. Showing their accounts.`, "success");
        showMessage("action-feedback", "", "");
    } catch (error) {
        currentCustomer = null;
        el("customer-account-content").hidden = true;
        renderCustomerSearch(error.data?.search);
        showMessage("customer-feedback", error.message, "error");
    } finally {
        setButtonsDisabled(["accessCustomerBtn"], false);
    }
}

// ---------- deposit / withdraw / transfer ----------

const ACTION_BUTTONS = ["depositBtn", "withdrawBtn", "transferBtn"];

async function runBankingAction(action) {
    if (!currentCustomer) {
        showMessage("action-feedback", "Access a customer account first.", "error");
        return;
    }

    const amount = el("amount").value.trim();
    const from = el("fromAccount").value;
    const to = el("toAccount").value;
    const customerId = currentCustomer.customerId;

    if (!isValidAmount(amount)) {
        showMessage("action-feedback",
            "Enter an amount greater than $0.00 with up to two decimal places.",
            "error");
        return;
    }

    if (action === "transfer" && from === to) {
        showMessage("action-feedback",
            "Choose two different accounts for a transfer.", "error");
        return;
    }

    setButtonsDisabled(ACTION_BUTTONS, true);
    showMessage("action-feedback", "Processing...", "loading");

    try {
        let result;

        if (action === "deposit") {
            result = await BankingApi.deposit(customerId, from, amount);
        } else if (action === "withdraw") {
            result = await BankingApi.withdraw(customerId, from, amount);
        } else {
            result = await BankingApi.transfer(customerId, from, to, amount);
        }

        renderCustomer(result.customer);
        showMessage("action-feedback",
            `${result.message} Saved by the C++ backend.`, "success");
        el("amount").value = "";
    } catch (error) {
        showMessage("action-feedback", error.message, "error");
    } finally {
        setButtonsDisabled(ACTION_BUTTONS, false);
    }
}

// ---------- connection status in the header ----------

async function showConnectionStatus() {
    const status = el("connection-status");

    if (BankingApi.isOpenedAsFile()) {
        status.textContent = "Backend not connected";
        status.dataset.state = "error";
        el("offline-banner").hidden = false;
        return;
    }

    try {
        const data = await BankingApi.getStatus();
        status.textContent =
            `Connected to C++ · ${data.transactions.toLocaleString("en-US")} transactions`;
        status.dataset.state = "success";
    } catch (error) {
        status.textContent = "Backend not connected";
        status.dataset.state = "error";
        el("offline-banner").hidden = false;
    }
}

// ---------- wire up the page ----------

el("accessCustomerBtn").addEventListener("click", handleCustomerAccess);

// Pressing Enter in the customer ID box works like clicking the button
el("customerId").addEventListener("keydown", event => {
    if (event.key === "Enter") {
        handleCustomerAccess();
    }
});

el("depositBtn").addEventListener("click", () => runBankingAction("deposit"));
el("withdrawBtn").addEventListener("click", () => runBankingAction("withdraw"));
el("transferBtn").addEventListener("click", () => runBankingAction("transfer"));

el("historyOrderBtn").addEventListener("click", function () {
    newestFirst = !newestFirst;
    this.textContent = newestFirst ? "Show oldest first" : "Show newest first";

    if (currentCustomer) {
        renderTransactions(currentCustomer);
    }
});

showConnectionStatus();
