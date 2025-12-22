#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <vector>
#include <sstream>

using json = nlohmann::json;

std::map<std::string, std::map<std::string, double>> user_sessions;

int get_priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double apply_op(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) throw std::runtime_error("Division by zero");
            return a / b;
        default: return 0;
    }
}

double evaluate_expression(std::string exp, const std::map<std::string, double>& vars) {
    std::stack<double> values;
    std::stack<char> ops;
    for (int i = 0; i < exp.length(); i++) {
        if (std::isspace(exp[i])) continue;
        if (std::isdigit(exp[i]) || exp[i] == '.') {
            std::string val;
            while (i < exp.length() && (std::isdigit(exp[i]) || exp[i] == '.')) val += exp[i++];
            values.push(std::stod(val)); i--;
        } else if (std::isalpha(exp[i])) {
            std::string var_name;
            while (i < exp.length() && std::isalnum(exp[i])) var_name += exp[i++];
            if (vars.count(var_name)) values.push(vars.at(var_name));
            else throw std::runtime_error("Unknown variable '" + var_name + "'");
            i--;
        } else if (exp[i] == '(') ops.push('(');
        else if (exp[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double v2 = values.top(); values.pop();
                double v1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(v1, v2, op));
            }
            if (!ops.empty()) ops.pop();
        } else {
            while (!ops.empty() && get_priority(ops.top()) >= get_priority(exp[i])) {
                double v2 = values.top(); values.pop();
                double v1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(v1, v2, op));
            }
            ops.push(exp[i]);
        }
    }
    while (!ops.empty()) {
        double v2 = values.top(); values.pop();
        double v1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(apply_op(v1, v2, op));
    }
    return values.empty() ? 0 : values.top();
}

int main() {
    httplib::Server svr;

    svr.Post("/calculate", [](const httplib::Request& req, httplib::Response& res) {
        json response_json = json::object();
        try {
            auto j = json::parse(req.body);

            std::string user = j.contains("user") ? j["user"].get<std::string>() : "";
            
            auto& current_vars = user_sessions[user];

            if (j.contains("cmd")) {
                if (j["cmd"] == "clean") {
                    current_vars.clear();
                } else if (j["cmd"] == "echo") {
                    response_json["res"] = "echo";
                }
            } 
            else if (j.contains("exp")) {
                std::stringstream ss(j["exp"].get<std::string>());
                std::string statement;
                double val = 0;
                bool last_was_assignment = false;

                while (std::getline(ss, statement, ';')) {
                    if (statement.find_first_not_of(" \t\n\r") == std::string::npos) continue;
                    size_t eq_pos = statement.find('=');
                    if (eq_pos != std::string::npos) {
                        std::string var_name = statement.substr(0, eq_pos);
                        std::string exp = statement.substr(eq_pos + 1);
                        var_name.erase(0, var_name.find_first_not_of(" "));
                        var_name.erase(var_name.find_last_not_of(" ") + 1);
                        val = evaluate_expression(exp, current_vars);
                        current_vars[var_name] = val;
                        last_was_assignment = true;
                    } else {
                        val = evaluate_expression(statement, current_vars);
                        last_was_assignment = false;
                    }
                }
                if (!last_was_assignment) response_json["res"] = val;
            }
        } catch (const std::exception& e) {
            response_json.clear();
            response_json["err"] = e.what();
        }
        res.set_content(response_json.dump(), "application/json");
    });

    std::cout << "Session-aware Server started at http://0.0.0.0:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}