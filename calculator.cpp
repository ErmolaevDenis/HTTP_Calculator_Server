#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <sstream>
#include <cctype>
#include <map>
#include <cmath>

// Функция для определения приоритета операций
int get_priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Выполнение базовой арифметики
double apply_op(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) throw std::runtime_error("Division by zero!");
            return a / b;
        default: return 0;
    }
}

// Основная функция вычисления
double evaluate(std::string expression) {
    std::stack<double> values;     // Стек для чисел
    std::stack<char> ops;          // Стек для операторов

    for (int i = 0; i < expression.length(); i++) {
        // Пропускаем пробелы
        if (std::isspace(expression[i])) continue;

        // Если число (включая многозначные и десятичные)
        if (std::isdigit(expression[i]) || expression[i] == '.') {
            std::string val;
            while (i < expression.length() && (std::isdigit(expression[i]) || expression[i] == '.')) {
                val += expression[i++];
            }
            values.push(std::stod(val));
            i--; // Возвращаем указатель, так как внешний цикл тоже инкрементирует
        }
        // Открывающая скобка
        else if (expression[i] == '(') {
            ops.push('(');
        }
        // Закрывающая скобка - вычисляем всё внутри до '('
        else if (expression[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(val1, val2, op));
            }
            if (!ops.empty()) ops.pop(); // Удаляем '('
        }
        // Операторы
        else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            while (!ops.empty() && get_priority(ops.top()) >= get_priority(expression[i])) {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(apply_op(val1, val2, op));
            }
            ops.push(expression[i]);
        }
    }

    // Довычисляем оставшееся в стеках
    while (!ops.empty()) {
        double val2 = values.top(); values.pop();
        double val1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(apply_op(val1, val2, op));
    }

    return values.top();
}

int main() {
    std::string input;
    std::cout << "Enter expression (e.g., 2 + 3 * (4 - 1)): " << std::endl;
    std::getline(std::cin, input);

    try {
        double result = evaluate(input);
        std::cout << "Result: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}