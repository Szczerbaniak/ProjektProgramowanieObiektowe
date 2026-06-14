#include <iostream>
#include <fstream>
#include <memory>
#include <boost/date_time/posix_time/posix_time.hpp>

#include "model/core/LogicContainer.h"
#include "model/client/ClientManager.h"
#include "model/room/RoomManager.h"
#include "model/rent/RentManager.h"

#include "model/rent/typedefs.h"
#include "model/client/Normal.h"
#include "model/client/Address.h"

std::string ptime_to_string(const boost::posix_time::ptime& t) {
    return boost::posix_time::to_simple_string(t);
}

int main() {

    LogicContainer hotelSystem;

    Address addr1("Piotrkow", "Slowackiego 12", "97-300");
    Address addr2("Lodz", "Piotrkowska 45", "90-001");
    auto typeNormal = std::make_shared<Normal>();

    ClientPtr client1 = hotelSystem.getClientManager().registerClient("123456", "Jan", "Kowalski", addr1, typeNormal);
    ClientPtr client2 = hotelSystem.getClientManager().registerClient("789101", "Anna", "Nowak", addr2, typeNormal);

    RoomPtr room1 = hotelSystem.getRoomManager().registerRoom(101, 120.0);
    RoomPtr room2 = hotelSystem.getRoomManager().registerRoom(102, 180.0);
    RoomPtr room3 = hotelSystem.getRoomManager().registerRoom(201, 250.0);

    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
    hotelSystem.getRentManager().rentRoom(client1, room1, now);
    hotelSystem.getRentManager().rentRoom(client2, room3, now - boost::posix_time::hours(5));

    std::ofstream csvFile("hotel_system_state.csv");

    if (csvFile.is_open()) {
        
        csvFile << "METADANE_RAPORTU\n";
        csvFile << "Klucz;Wartosc\n";
        csvFile << "Nazwa systemu;RoomRental System\n";
        csvFile << "Data wygenerowania;" << ptime_to_string(now) << "\n\n";

        csvFile << "TABELA_KLIENTOW\n";
        csvFile << "Numer_ID;Imie;Nazwisko\n";
        for (const auto& client : hotelSystem.getClientManager().findAllClients()) {
            csvFile << client->getPersonalId() << ";"
                    << client->getFirstName() << ";"
                    << client->getLastName() << "\n";
        }
        csvFile << "\n";

        csvFile << "TABELA_POKOI\n";
        csvFile << "Numer_Pokoju;Cena_Bazowa\n"; 
        for (const auto& room : hotelSystem.getRoomManager().findAllRooms()) {
            csvFile << room->getRoomNumber() << ";"
                    << room->getBasePrice() << "\n";
        }
        csvFile << "\n";

        csvFile << "TABELA_WYNAJMOW\n";
        csvFile << "Numer_Pokoju;ID_Klienta;Data_Rozpoczecia\n"; 
        for (const auto& rent : hotelSystem.getRentManager().findAllRents()) {
            csvFile << rent->getRoom()->getRoomNumber() << ";"
                    << rent->getClient()->getPersonalId() << ";"
                    << ptime_to_string(rent->getBeginTime()) << "\n";
        }

        csvFile.close();
        std::cout << "Stan systemu zostal zapisany do pliku: hotel_system_state.csv" << std::endl;
        std::cout << "Możesz terz otworzyć ten plik bezpośrednio w programie Excel lub LibreOffice Calc!" << std::endl;
    } else {
        std::cerr << "Nie udalo sie otworzyc pliku CSV do zapisu." << std::endl;
        return 1;
    }

    return 0;
}