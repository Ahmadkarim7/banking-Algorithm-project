// All communication with the C++ server lives here.
// Every function returns a Promise with the parsed JSON response.
// Failed requests throw an Error whose message can be shown to the user;
// error.data holds the server's JSON body (if any).

const BankingApi = (() => {
    const OFFLINE_MESSAGE =
        "Cannot reach the C++ server. Start it with `make serve` " +
        "and open http://localhost:8080.";

    async function request(path, options = {}) {
        let response;

        try {
            response = await fetch(path, options);
        } catch (networkError) {
            throw new Error(OFFLINE_MESSAGE);
        }

        let data = null;

        try {
            data = await response.json();
        } catch (parseError) {
            // Non-JSON response; handled below.
        }

        if (!response.ok) {
            const error = new Error(
                data?.error || `Request failed (HTTP ${response.status}).`
            );
            error.status = response.status;
            error.data = data;
            throw error;
        }

        return data;
    }

    // Sends form fields as application/x-www-form-urlencoded.
    function post(path, fields) {
        return request(path, {
            method: "POST",
            body: new URLSearchParams(fields)
        });
    }

    return {
        // True when the page was opened as a file instead of through the server.
        isOpenedAsFile: () => window.location.protocol === "file:",

        offlineMessage: OFFLINE_MESSAGE,

        getStatus: () => request("/api/status"),

        getCustomer: customerId =>
            request(`/api/customers/${encodeURIComponent(customerId)}`),

        deposit: (customerId, account, amount) =>
            post("/api/deposit", { customerId, account, amount }),

        withdraw: (customerId, account, amount) =>
            post("/api/withdraw", { customerId, account, amount }),

        transfer: (customerId, from, to, amount) =>
            post("/api/transfer", { customerId, from, to, amount }),

        search: (mode, value, condition) =>
            request("/api/search?" +
                new URLSearchParams({ mode, value, condition }))
    };
})();
