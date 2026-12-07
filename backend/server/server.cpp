// Local web server that connects the dashboard (frontend/) to the C++ backend.
//
//   make serve            -> http://localhost:8080
//
// Usage: ./banking_server [dataset.csv] [port] [frontend-folder]
//
// The server only listens on 127.0.0.1, so it is reachable from this
// computer only. It serves the dashboard files and a small JSON API:
//
//   GET  /api/status
//   GET  /api/customers/<id>
//   POST /api/deposit    customerId, account, amount
//   POST /api/withdraw   customerId, account, amount
//   POST /api/transfer   customerId, from, to, amount
//   GET  /api/search?mode=id|amount&value=...&condition=greater|exact

#include "BankingApp.h"
#include "httplib.h"

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace {

void send(httplib::Response& res, const ApiResult& result) {
    res.status = result.status;
    res.set_header("Cache-Control", "no-store");
    res.set_content(result.json, "application/json");
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string dataset = argc > 1 ? argv[1] : "data/transactions.csv";
    int port = 8080;
    std::string frontend = argc > 3 ? argv[3] : "frontend";

    if (argc > 2) {
        try {
            port = std::stoi(argv[2]);
        } catch (const std::exception&) {
            std::cerr << "Invalid port: " << argv[2] << '\n';
            return 1;
        }
    }

    if (!fs::exists(dataset)) {
        std::cerr << "Dataset not found: " << dataset << '\n'
                  << "Place transactions.csv in the data/ folder.\n";
        return 1;
    }

    if (!fs::is_directory(frontend)) {
        std::cerr << "Frontend folder not found: " << frontend << '\n'
                  << "Run this from the project root (use `make serve`).\n";
        return 1;
    }

    // Saved banking data goes next to the dataset.
    fs::path dataDir = fs::path(dataset).parent_path();
    if (dataDir.empty()) {
        dataDir = ".";
    }

    BankingDataPaths paths{
        dataset,
        (dataDir / "banking_journal.txt").string(),
        (dataDir / "banking_activity.csv").string(),
        (dataDir / "banking_transactions.csv").string(),
        (dataDir / "account_balances.csv").string()
    };

    std::cout << "Loading " << dataset << " and building data structures...\n";

    std::unique_ptr<BankingApp> app;

    try {
        app = std::make_unique<BankingApp>(paths);
    } catch (const std::exception& e) {
        std::cerr << "Startup failed: " << e.what() << '\n';
        return 1;
    }

    std::cout << app->status().json << "\n";

    httplib::Server server;

    server.Get("/api/status", [&](const httplib::Request&, httplib::Response& res) {
        send(res, app->status());
    });

    server.Get(R"(/api/customers/([^/]+))",
               [&](const httplib::Request& req, httplib::Response& res) {
        send(res, app->customer(req.matches[1]));
    });

    server.Post("/api/deposit", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, app->deposit(req.get_param_value("customerId"),
                               req.get_param_value("account"),
                               req.get_param_value("amount")));
    });

    server.Post("/api/withdraw", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, app->withdraw(req.get_param_value("customerId"),
                                req.get_param_value("account"),
                                req.get_param_value("amount")));
    });

    server.Post("/api/transfer", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, app->transfer(req.get_param_value("customerId"),
                                req.get_param_value("from"),
                                req.get_param_value("to"),
                                req.get_param_value("amount")));
    });

    server.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, app->search(req.get_param_value("mode"),
                              req.get_param_value("value"),
                              req.get_param_value("condition")));
    });

    // Serve index.html, css/ and js/ from the frontend folder.
    server.set_mount_point("/", frontend);

    // Unknown URLs and unexpected errors get a JSON message.
    server.set_error_handler([](const httplib::Request&, httplib::Response& res) {
        if (res.body.empty()) {
            res.set_content("{\"error\":\"Not found\"}", "application/json");
        }
    });

    server.set_exception_handler(
        [](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
            std::string message = "Internal server error";
            try {
                std::rethrow_exception(ep);
            } catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << '\n';
            } catch (...) {
            }
            res.status = 500;
            res.set_content("{\"error\":\"" + message + "\"}", "application/json");
        });

    std::cout << "\nDashboard ready: http://localhost:" << port
              << "\nPress Ctrl+C to stop.\n" << std::flush;

    if (!server.listen("127.0.0.1", port)) {
        std::cerr << "Could not start on port " << port
                  << ". Is another server already using it? "
                  << "Try: make serve PORT=8081\n";
        return 1;
    }

    return 0;
}
