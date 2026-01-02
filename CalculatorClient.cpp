#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: calc [-u user] <-e expression | -c command>\n";
        return 1;
    }

    std::string user = "";
    std::string flag = "";
    std::string value = "";
    std::vector<std::string> expression_parts;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-u" && i + 1 < argc) {
            user = argv[++i];
        } else if (arg == "-c" && i + 1 < argc) {
            flag = "-c";
            value = argv[++i];
        } else if (arg == "-e" && i + 1 < argc) {
            flag = "-e";
            for (int j = i + 1; j < argc; ++j) {
                expression_parts.push_back(argv[j]);
            }
            break;
        }
    }

    json request_json = json::object();
    if (!user.empty()) request_json["user"] = user;

    if (flag == "-c") {
        request_json["cmd"] = value;
    } else if (flag == "-e") {
        std::string exp;
        for (const auto& s : expression_parts) exp += s + " ";
        request_json["exp"] = exp;
    } else {
        return 1;
    }

    httplib::Client cli("localhost", 8080);
    auto res = cli.Post("/calculate", request_json.dump(), "application/json");

    if (res && res->status == 200) {
        auto j_res = json::parse(res->body);
        if (j_res.contains("res")) {
            if (j_res["res"].is_number()) std::cout << j_res["res"] << std::endl;
            else std::cout << j_res["res"].get<std::string>() << std::endl;
        } else if (j_res.contains("err")) {
            std::cerr << "error: " << j_res["err"].get<std::string>() << std::endl;
        }
    } else {
        std::cerr << "Connection error\n";
        return 1;
    }

    return 0;
}