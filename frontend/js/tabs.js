document.addEventListener("DOMContentLoaded", () => {
    const buttons = document.querySelectorAll(".tab-button");
    const panels = document.querySelectorAll(".tab-panel");

    function showTab(selectedId) {
        panels.forEach(panel => {
            panel.hidden = panel.id !== selectedId;
        });

        buttons.forEach(button => {
            const isActive = button.dataset.tab === selectedId;

            button.classList.toggle("active", isActive);
            button.setAttribute("aria-pressed", String(isActive));
        });
    }

    buttons.forEach(button => {
        button.addEventListener("click", () => {
            showTab(button.dataset.tab);
        });
    });

    showTab("banking-panel");
});
