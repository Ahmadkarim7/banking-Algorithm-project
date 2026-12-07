document.addEventListener("DOMContentLoaded", () => {
    const algorithmSelect = document.getElementById("complexity-algorithm");
    const datasetSelect = document.getElementById("complexity-dataset");

    const algorithms = {
        linear: {
            name: "Linked List Linear Search",
            category: "searching",
            structure: "Doubly Linked List",
            best: "O(1)",
            average: "O(n)",
            worst: "O(n)",
            explanation: "Checks transaction nodes one at a time until the requested transaction ID is found.",
            example: "Searching for a transaction ID in the doubly linked list."
        },
        binary: {
            name: "Vector Binary Search",
            category: "searching",
            structure: "Sorted Vector",
            best: "O(1)",
            average: "O(log n)",
            worst: "O(log n)",
            explanation: "Checks the middle element and repeatedly reduces the search range by half. The vector must already be sorted by transaction ID.",
            example: "Finding a transaction ID in a sorted vector."
        },
        "linked-merge": {
            name: "Linked List Merge Sort",
            category: "sorting",
            structure: "Doubly Linked List",
            best: "O(n log n)",
            average: "O(n log n)",
            worst: "O(n log n)",
            explanation: "Divides transaction nodes into smaller groups and merges them into sorted order.",
            example: "Sorting linked-list transactions by amount."
        },
        "vector-merge": {
            name: "Vector Merge Sort",
            category: "sorting",
            structure: "Vector",
            best: "O(n log n)",
            average: "O(n log n)",
            worst: "O(n log n)",
            explanation: "Divides the vector into halves, sorts each half, and merges the results.",
            example: "Sorting transaction amounts using a vector."
        },
        quick: {
            name: "Quick Sort",
            category: "sorting",
            structure: "Vector",
            best: "O(n log n)",
            average: "O(n log n)",
            worst: "O(n²)",
            explanation: "Partitions transactions around a pivot. Balanced partitions are efficient, but highly unbalanced partitions can cause quadratic time.",
            example: "Sorting transaction amounts using pivot-based partitioning."
        },
        heap: {
            name: "Heap Sort",
            category: "sorting",
            structure: "Vector",
            best: "O(n log n)",
            average: "O(n log n)",
            worst: "O(n log n)",
            explanation: "Builds a max heap and repeatedly moves the largest amount into its final sorted position.",
            example: "Sorting transaction amounts using a max heap."
        }
    };

    function updateComplexity() {
        const selected = algorithms[algorithmSelect.value];
        const size = datasetSelect.value;

        const results =
            window.BANKING_DSA_BENCHMARKS?.[size]?.[selected.category];

        const measurement = results?.find(
            result => result.name === selected.name
        );

        document.getElementById("complexity-title").textContent =
            selected.name;

        document.getElementById("complexity-structure").textContent =
            selected.structure;

        document.getElementById("complexity-best").textContent =
            selected.best;

        document.getElementById("complexity-average").textContent =
            selected.average;

        document.getElementById("complexity-worst").textContent =
            selected.worst;

        document.getElementById("complexity-explanation").textContent =
            selected.explanation;

        document.getElementById("complexity-example").textContent =
            selected.example;

        document.getElementById("complexity-time").textContent =
            measurement
                ? measurement.timeUs.toLocaleString("en-US", {
                    minimumFractionDigits: 4,
                    maximumFractionDigits: 4
                  }) + " µs"
                : "No recorded measurement";
    }

    algorithmSelect.addEventListener("change", updateComplexity);
    datasetSelect.addEventListener("change", updateComplexity);

    updateComplexity();
});
