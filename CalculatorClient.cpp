#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;

void print_usage() {
    std::cout << "Usage:\n"
              << "  calc -c <command>       Send a command (e.g., echo, clean)\n"
              << "  calc -e <expression>    Evaluate an expression or assignment\n"
              << "Examples:\n"
              << "  calc -c echo\n"
              << "  calc -e pi = 3.14\n"
              << "  calc -e \"radius = 10; 2 * pi * radius\"\n"
              << "  calc -c clean\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage();
        return 1;
    }

    std::string flag = argv[1];
    json request_json = json::object();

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
            } 
            else if (j_res.contains("err")) {
                std::cerr << "error: " << j_res["err"].get<std::string>() << std::endl;
            }
        } else {
            std::cerr << "Server Error: Status code " << res->status << std::endl;
        }
    } else {
        auto err = res.error();
        std::cerr << "HTTP Error: " << httplib::to_string(err) << std::endl;
        std::cerr << ">>> Is the CalculatorServer running?" << std::endl;
        return 1;
    }

    return 0;
}