#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;

void print_usage() {
    std::cout << "Usage:\n"
              << "  calc -c <command>       Send a command (e.g., echo)\n"
              << "  calc -e <expression>    Evaluate a mathematical expression\n"
              << "Example:\n"
              << "  calc -e 2 + 2 * 2\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage();
        return 1;
    }

    std::string flag = argv[1];
    json request_json;

    if (flag == "-c") {
        request_json["cmd"] = argv[2];
    } 
    else if (flag == "-e") {
        std::string expression;
        for (int i = 2; i < argc; ++i) {
            expression += argv[i];
            if (i < argc - 1) expression += " ";
        }
        request_json["exp"] = expression;
    } 
    else {
        print_usage();
        return 1;
    }

    httplib::Client cli("localhost", 8080);

    cli.set_connection_timeout(0, 500000);

    auto res = cli.Post("/calculate", request_json.dump(), "application/json");

    if (res) {
        if (res->status == 200) {
            auto j_res = json::parse(res->body);
            
            if (j_res.contains("res")) {
                if (j_res["res"].is_number()) {
                    std::cout << j_res["res"] << std::endl;
                } else {
                    std::cout << j_res["res"].get<std::string>() << std::endl;
                }
            } else if (j_res.contains("error")) {
                std::cerr << "Error: " << j_res["error"] << std::endl;
            }
        } else {
            std::cerr << "Server returned status: " << res->status << std::endl;
        }
    } else {
        auto err = res.error();
        std::cerr << "HTTP Error: " << httplib::to_string(err) << std::endl;
        std::cerr << "Make sure the server is running!" << std::endl;
    }

    return 0;
}