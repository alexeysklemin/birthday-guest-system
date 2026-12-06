// main.cpp

#include <iostream>
#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>

// Подключаем твой сервис
#include "server/chat_service.h"

void RunServer() {
    // 1. Адрес и порт, где будет слушать сервер
    std::string server_address("0.0.0.0:50051");

    // 2. Создаем экземпляр твоего сервиса
    GuestServiceImpl service;

    // 3. Создаем билдер (конструктор сервера)
    grpc::ServerBuilder builder;

    // 4. Говорим билдеру использовать незащищенное соединение (для тестов)
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());

    // 5. РЕГИСТРАЦИЯ СЕРВИСА
    // Это самая важная строка. Мы говорим gRPC: 
    // "Все запросы к RegService обрабатывай через объект service"
    builder.RegisterService(&service);

    // 6. Собираем и запускаем сервер
    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    
    std::cout << "[MAIN] Сервер запущен и слушает порт " << server_address << std::endl;

    // 7. Ждем...
    // Эта команда блокирует основной поток, пока сервер работает.
    // Если её убрать, программа сразу закроется.
    server->Wait();
}

int main(int argc, char** argv) {
    RunServer();
    return 0;
}