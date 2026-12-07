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
            "Enter a value to prepare your search.";

        document.getElementById("search-match-count").textContent = "—";
        document.getElementById("search-match-percent").textContent = "—";
        document.getElementById("search-linear-us").textContent = "— µs";
        document.getElementById("search-vector-us").textContent = "— µs";
    }


    function validateAndPrepareSearch() {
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

        feedback.textContent =
            `Valid input for ${description}. ` +
            "C++ search integration is pending; " +
            "no results or execution times have been measured yet.";
    }

    document.getElementById("run-search-btn")
        .addEventListener("click", validateAndPrepareSearch);

    mode.addEventListener("change", updateSearchMode);
    updateSearchMode();
});
