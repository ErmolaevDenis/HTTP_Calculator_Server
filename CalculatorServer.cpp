#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <vector>
#include <sstream>

using json = nlohmann::json;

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
            while (i < exp.length() && (std::isdigit(exp[i]) || exp[i] == '.'))
                val += exp[i++];
            values.push(std::stod(val));
            i--;
        } 
        else if (std::isalpha(exp[i])) {
            std::string var_name;
            while (i < exp.length() && std::isalnum(exp[i]))
                var_name += exp[i++];
            
            if (vars.find(var_name) != vars.end()) {
                values.push(vars.at(var_name));
            } else {
                throw std::runtime_error("Unknown variable '" + var_name + "'");
            }
            i--;
        }
        else if (exp[i] == '(') {
            ops.push('(');
        } else if (exp[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double v2 = values.top(); values.pop();
                double v1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(v1, v2, op));
            }
            if (!ops.empty()) ops.pop();
        } else if (exp[i] == '+' || exp[i] == '-' || exp[i] == '*' || exp[i] == '/') {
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

double process_full_input(std::string input, std::map<std::string, double>& vars) {
    std::stringstream ss(input);
    std::string statement;
    double last_result = 0;

    while (std::getline(ss, statement, ';')) {
        if (statement.find_first_not_of(" \t\n\r") == std::string::npos) continue;

        size_t eq_pos = statement.find('=');
        if (eq_pos != std::string::npos) {
            std::string var_name = statement.substr(0, eq_pos);
            std::string expression = statement.substr(eq_pos + 1);
            
            var_name.erase(0, var_name.find_first_not_of(" "));
            var_name.erase(var_name.find_last_not_of(" ") + 1);

            last_result = evaluate_expression(expression, vars);
            vars[var_name] = last_result;
        } else {
            last_result = evaluate_expression(statement, vars);
        }
    }
    return last_result;
}

int main() {
    httplib::Server svr;

    svr.Post("/calculate", [](const httplib::Request& req, httplib::Response& res) {
        json response_json;
        std::map<std::string, double> session_vars;

        try {
            auto j = json::parse(req.body);

            if (j.contains("cmd") && j["cmd"] == "echo") {
                response_json["res"] = "echo";
            } 
            else if (j.contains("exp")) {
                double result = process_full_input(j["exp"], session_vars);
                response_json["res"] = result;
            } else {
                response_json["err"] = "Invalid request format";
            }
        } catch (const std::exception& e) {
            response_json["err"] = e.what();
        }

        res.set_content(response_json.dump(), "application/json");
    });

    std::cout << "Advanced Calc Server started at http://0.0.0.0:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}