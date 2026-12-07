document.addEventListener("DOMContentLoaded", () => {
    const mode = document.getElementById("search-mode");
    const value = document.getElementById("search-value");
    const valueLabel = document.querySelector('label[for="search-value"]');
    const condition = document.getElementById("search-condition");
    const conditionLabel =
        document.querySelector('label[for="search-condition"]');

    function updateSearchMode() {
        const searchingById = mode.value === "id";

        valueLabel.textContent = searchingById
            ? "Enter Transaction ID"
            : "Enter Amount ($)";

        value.placeholder = searchingById ? "1004" : "900.00";
        value.min = searchingById ? "1" : "0";
        value.step = searchingById ? "1" : "0.01";
        value.value = "";

        condition.style.display = searchingById ? "none" : "";
        conditionLabel.style.display = searchingById ? "none" : "";

        document.getElementById("search-feedback").textContent =
            "Enter a value and click Run Algorithms.";
        document.getElementById("search-results").replaceChildren();
        document.getElementById("search-results-status").textContent =
            "Run a search to view matching records.";
        document.getElementById("search-runs").textContent = "";
        document.getElementById("search-vector-complexity").textContent =
            searchingById ? "Binary search by ID: O(log n)"
                          : "Binary search range count: O(log n)";

        document.getElementById("search-match-count").textContent = "—";
        document.getElementById("search-match-percent").textContent = "—";
        document.getElementById("search-linear-us").textContent = "— µs";
        document.getElementById("search-vector-us").textContent = "— µs";
    }


    const runButton = document.getElementById("run-search-btn");

    function renderSearchResults(data) {
        document.getElementById("search-match-count").textContent =
            data.matches.toLocaleString("en-US");
        document.getElementById("search-match-percent").textContent =
            data.percent.toLocaleString("en-US", { maximumFractionDigits: 4 }) + "%";
        document.getElementById("search-linear-us").textContent =
            formatMicroseconds(data.linearUs);
        document.getElementById("search-vector-us").textContent =
            formatMicroseconds(data.vectorUs);
        document.getElementById("search-vector-complexity").textContent =
            data.vectorComplexity;
        document.getElementById("search-runs").textContent =
            `Averages of ${data.linearRuns} linked-list and ${data.vectorRuns} ` +
            `vector searches over ${data.total.toLocaleString("en-US")} transactions.` +
            (data.resultsMatch ? " Both structures returned the same result."
                               : " Warning: the two structures disagreed.");

        const list = document.getElementById("search-results");
        list.replaceChildren();

        for (const t of data.results) {
            const row = document.createElement("li");
            const description = document.createElement("span");
            const amount = document.createElement("strong");

            description.textContent =
                `#${t.id} | Customer ${t.customerId} | ` +
                `${formatTimestamp(t.timestamp)} | ${t.category}`;

            if (t.isFraud) {
                const flag = document.createElement("span");
                flag.className = "fraud-flag";
                flag.textContent = "Fraud in dataset";
                description.append(" ", flag);
            }

            amount.textContent = formatMoney(t.amountCents);
            row.append(description, amount);
            list.append(row);
        }

        document.getElementById("search-results-status").textContent =
            data.matches === 0
                ? "No matching transactions."
                : `Showing ${data.results.length} of ` +
                  `${data.matches.toLocaleString("en-US")} matching transactions.`;
    }

    // Sorting is done once when the server starts; show that cost separately.
    async function showPreparationCosts() {
        const target = document.getElementById("search-preparation");

        try {
            const status = await BankingApi.getStatus();
            target.textContent =
                "One-time sorting preparation when the server started: " +
                status.preparation
                    .map(p => `${p.vector} (${p.algorithm}) ${p.ms.toLocaleString("en-US")} ms`)
                    .join(" · ") +
                ". Not included in the search times above.";
        } catch (error) {
            target.textContent = "Sorting preparation times are unavailable.";
        }
    }

    async function validateAndPrepareSearch() {
        const raw = value.value.trim();
        const searchingById = mode.value === "id";
        const number = Number(raw);

        const validId =
            /^[1-9][0-9]*$/.test(raw) &&
            Number.isSafeInteger(number);

        const validAmount =
            /^[0-9]+([.][0-9]{1,2})?$/.test(raw) &&
            Number.isSafeInteger(Math.round(number * 100));

        const feedback = document.getElementById("search-feedback");

        // Never leave results from an earlier search on screen.
        document.getElementById("search-match-count").textContent = "—";
        document.getElementById("search-match-percent").textContent = "—";
        document.getElementById("search-linear-us").textContent = "— µs";
        document.getElementById("search-vector-us").textContent = "— µs";
        document.getElementById("search-results").replaceChildren();
        document.getElementById("search-results-status").textContent =
            "No search results available yet.";

        if (searchingById && !validId) {
            feedback.textContent =
                "Enter a positive whole-number transaction ID.";
            return;
        }

        if (!searchingById && !validAmount) {
            feedback.textContent =
                "Enter a valid dollar amount with up to two decimal places.";
            return;
        }

        const description = searchingById
            ? `transaction ID ${number}`
            : `transactions ${condition.value === "greater"
                ? "greater than"
                : "equal to"} $${number.toFixed(2)}`;

        runButton.disabled = true;
        feedback.textContent = `Running C++ searches for ${description}...`;

        try {
            const data = await BankingApi.search(
                mode.value, raw, condition.value);

            renderSearchResults(data);
            feedback.textContent = `Search complete for ${description}.`;
        } catch (error) {
            feedback.textContent = error.message;
        } finally {
            runButton.disabled = false;
        }
    }

    runButton.addEventListener("click", validateAndPrepareSearch);

    // Pressing Enter in the value box runs the search
    value.addEventListener("keydown", event => {
        if (event.key === "Enter") {
            validateAndPrepareSearch();
        }
    });

    mode.addEventListener("change", updateSearchMode);
    updateSearchMode();

    if (!BankingApi.isOpenedAsFile()) {
        showPreparationCosts();
    }
});
