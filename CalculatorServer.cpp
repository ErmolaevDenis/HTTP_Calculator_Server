#include "/app/httplib.h"
#include "/app/json.hpp"
#include <iostream>
#include <stack>
#include <string>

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

double evaluate(std::string expression) {
    std::stack<double> values;
    std::stack<char> ops;
    for (int i = 0; i < expression.length(); i++) {
        if (std::isspace(expression[i])) continue;
        if (std::isdigit(expression[i]) || expression[i] == '.') {
            std::string val;
            while (i < expression.length() && (std::isdigit(expression[i]) || expression[i] == '.'))
                val += expression[i++];
            values.push(std::stod(val));
            i--;
        } else if (expression[i] == '(') {
            ops.push('(');
        } else if (expression[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double v2 = values.top(); values.pop();
                double v1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(v1, v2, op));
            }
            if (!ops.empty()) ops.pop();
        } else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            while (!ops.empty() && get_priority(ops.top()) >= get_priority(expression[i])) {
                double v2 = values.top(); values.pop();
                double v1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(v1, v2, op));
            }
            ops.push(expression[i]);
        }
    }
    while (!ops.empty()) {
        double v2 = values.top(); values.pop();
        double v1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(apply_op(v1, v2, op));
    }
    return values.top();
}

int main() {
    httplib::Server svr;

    svr.Post("/calculate", [](const httplib::Request& req, httplib::Response& res) {
        json response_json;
        try {
            auto j = json::parse(req.body);

            if (j.contains("cmd") && j["cmd"] == "echo") {
                response_json["res"] = "echo";
            } 

            else if (j.contains("exp")) {
                std::string expression = j["exp"];
                double result = evaluate(expression);
                response_json["res"] = result;
            } 
            else {
                response_json["error"] = "Invalid request format";
            }
        } catch (const std::exception& e) {
            response_json["error"] = e.what();
        }

        res.set_content(response_json.dump(), "application/json");
    });

    std::cout << "Calculator Server started at http://0.0.0.0:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}