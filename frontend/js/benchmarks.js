document.addEventListener("DOMContentLoaded", () => {
    const datasetSelect = document.getElementById("benchmark-dataset");
    const categorySelect = document.getElementById("benchmark-category");
    const chart = document.getElementById("benchmark-chart");
    const tableBody = document.getElementById("benchmark-results-body");
    const note = document.getElementById("benchmark-note");

    const benchmarks = window.BANKING_DSA_BENCHMARKS;

    function formatTime(time) {
        return Number(time).toLocaleString("en-US", {
            minimumFractionDigits: 4,
            maximumFractionDigits: 4
        });
    }

    function renderBenchmarks() {
        const size = datasetSelect.value;
        const category = categorySelect.value;

        const results = benchmarks?.[size]?.[category];

        chart.replaceChildren();
        tableBody.replaceChildren();

        if (!results || results.length === 0) {
            chart.textContent = "No benchmark data available.";
            return;
        }

        const maxTime = Math.max(...results.map(r => r.timeUs));

        for (const result of results) {
            // Create chart row
            const row = document.createElement("div");
            row.className = "benchmark-bar-row";

            const label = document.createElement("div");
            label.className = "benchmark-bar-label";

            const name = document.createElement("span");
            name.textContent = result.name;

            const time = document.createElement("span");
            time.textContent = formatTime(result.timeUs) + " µs";

            label.append(name, time);

            const track = document.createElement("div");
            track.className = "benchmark-bar-track";

            const fill = document.createElement("div");
            fill.className = "benchmark-bar-fill";

            fill.style.width =
                (maxTime > 0 ? (result.timeUs / maxTime) * 100 : 0) + "%";

            // Keep very small, nonzero measurements visible.
            fill.style.minWidth = result.timeUs > 0 ? "3px" : "0";

            track.append(fill);
            row.append(label, track);
            chart.append(row);

            // Create results table row
            const tr = document.createElement("tr");

            const nameCell = document.createElement("td");
            nameCell.textContent = result.name;

            const timeCell = document.createElement("td");
            timeCell.textContent = formatTime(result.timeUs);

            const complexityCell = document.createElement("td");
            complexityCell.textContent = result.complexity;

            tr.append(nameCell, timeCell, complexityCell);
            tableBody.append(tr);
        }

        note.textContent =
            "Recorded averages from five C++ trials using " +
            Number(size).toLocaleString("en-US") +
            " transactions. Times are in microseconds (µs). " +
            "Shorter bars indicate faster execution. " +
            "Very small nonzero bars have a minimum visible width. " +
            (category === "searching"
                ? "Searching uses an existing transaction ID. Binary Search excludes sorting preparation."
                : category === "sorting"
                ? "Quick Sort has O(n log n) average-case complexity and O(n²) worst-case complexity."
                : "Insertion measures appending at the end (vector capacity reserved). Deletion includes searching by transaction ID before removal. Very small insertion timings are sensitive to timer resolution.");
    }

    datasetSelect.addEventListener("change", renderBenchmarks);
    categorySelect.addEventListener("change", renderBenchmarks);

    renderBenchmarks();
});
