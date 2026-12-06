// src/server/chat_service.cpp 
#include "server/chat_service.h"

#include <iostream>

GuestServiceImpl::GuestServiceImpl()
{
    // 1. Создаем Арену. Она будет жить всё время работы сервера.
    arena_ = new google::protobuf::Arena();

    // 2. Создаем список ВНУТРИ арены. 
    // Обрати внимание: первый аргумент - указатель на арену!
    list_ = google::protobuf::Arena::CreateMessage<chat::GuestList>(arena_);

    // 3. Добавляем тестового гостя (он тоже автоматически окажется в памяти арены)
    auto* guest = list_->add_guests();
    guest->set_name("TestUser");
    guest->set_age(25);
    
    std::cout << "[SERVER] Arena initialized.\n";
}

GuestServiceImpl::~GuestServiceImpl()
{
    // 4. Удаляем арену. ВСЕ объекты, созданные через неё, удалятся сами.
    delete arena_;
    std::cout << "[SERVER] Arena destroyed.\n";
}

// Реализация метода GetData
grpc::Status GuestServiceImpl::GetData(grpc::ServerContext* context,
                                       const chat::DataRequest* request,
                                       chat::DataResponse* response)
							   
{
    std::cout << "[SERVER] Вызван метод GetData!\n";
	    // Ищем в списке Protobuf
    for (const auto& guest : list_->guests()) 
	{
        if (guest.name() == request->key()) 
		{
            response->mutable_value()->CopyFrom(guest); // Копируем найденного
            response->set_found(true);
            return grpc::Status::OK;
        }
    }
    response->set_found(false);
    return grpc::Status::OK;
}
