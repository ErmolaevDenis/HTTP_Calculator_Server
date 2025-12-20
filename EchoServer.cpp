#include "/app/httplib.h"
#include <iostream>

int main() {
    httplib::Server svr;

    // Обработка POST-запроса на путь /echo
    svr.Post("/echo", [](const httplib::Request& req, httplib::Response& res) {
        std::cout << "Received request: " << req.body << std::endl;
        res.set_content(req.body, "text/plain"); // Возвращаем то же самое тело
    });

    // Обработка GET-запроса для проверки
    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("pong", "text/plain");
    });

    std::cout << "Server started at http://0.0.0.0:8080" << std::endl;
    
    // Слушаем 0.0.0.0, чтобы Docker мог перехватить трафик
    svr.listen("0.0.0.0", 8080);

    return 0;
}