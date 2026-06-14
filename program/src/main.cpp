#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
#include <string>
#include <boost/date_time/posix_time/posix_time.hpp>

#include "model/core/LogicContainer.h"
#include "model/client/ClientManager.h"
#include "model/room/RoomManager.h"
#include "model/rent/RentManager.h"
#include "model/rent/typedefs.h"
#include "model/client/Normal.h"
#include "model/client/Address.h"

std::string ptime_to_string(const boost::posix_time::ptime& t) {
    return boost::posix_time::to_iso_extended_string(t);
}

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

void loadStateFromFile(LogicContainer& system, const std::string& filename) {
    std::ifstream csvFile(filename);
    if (!csvFile.is_open()) {
        std::cout << "Brak pliku zapisu (" << filename << "). Rozpoczynam z czystym systemem.\n";
        return;
    }

    std::string line;
    std::string currentSection = "";
    
    auto typeNormal = std::make_shared<Normal>();
    Address dummyAddr("Nieznane", "Nieznana 1", "00-000"); 

    while (std::getline(csvFile, line)) {
        if (line.empty() || line == "\r") continue;

        if (line.find("TABELA_KLIENTOW") != std::string::npos) { currentSection = "CLIENTS"; std::getline(csvFile, line); continue; }
        if (line.find("TABELA_POKOI") != std::string::npos) { currentSection = "ROOMS"; std::getline(csvFile, line); continue; }
        if (line.find("TABELA_WYNAJMOW") != std::string::npos) { currentSection = "RENTS"; std::getline(csvFile, line); continue; }
        if (line.find("METADANE") != std::string::npos) { currentSection = "META"; continue; }

        auto tokens = split(line, ';');
        if (tokens.size() < 2) continue; 

        if (currentSection == "CLIENTS" && tokens.size() >= 3) {
            system.getClientManager().registerClient(tokens[0], tokens[1], tokens[2], dummyAddr, typeNormal);
        }
        else if (currentSection == "ROOMS" && tokens.size() >= 2) {
            system.getRoomManager().registerRoom(std::stoi(tokens[0]), std::stod(tokens[1]));
        }
        else if (currentSection == "RENTS" && tokens.size() >= 3) {
            auto room = system.getRoomManager().getRoom(std::stoi(tokens[0]));
            auto client = system.getClientManager().getClient(tokens[1]);
            
            if (room != nullptr && client != nullptr) {
                boost::posix_time::ptime beginTime = boost::posix_time::from_iso_extended_string(tokens[2]);
                system.getRentManager().rentRoom(client, room, beginTime);
            }
        }
    }
    
    csvFile.close();
    std::cout << "Stan systemu wczytany poprawnie z pliku!\n";
}

void saveStateToFile(LogicContainer& system, const std::string& filename) {
    std::ofstream csvFile(filename);
    if (!csvFile.is_open()) {
        std::cerr << "Nie udalo sie otworzyc pliku CSV do zapisu." << std::endl;
        return;
    }

    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();

    csvFile << "METADANE_RAPORTU\n";
    csvFile << "Klucz;Wartosc\n";
    csvFile << "Nazwa systemu;RoomRental System\n";
    csvFile << "Data wygenerowania;" << ptime_to_string(now) << "\n\n";

    csvFile << "TABELA_KLIENTOW\n";
    csvFile << "Numer_ID;Imie;Nazwisko\n";
    for (const auto& client : system.getClientManager().findAllClients()) {
        csvFile << client->getPersonalId() << ";"
                << client->getFirstName() << ";"
                << client->getLastName() << "\n";
    }
    csvFile << "\n";

    csvFile << "TABELA_POKOI\n";
    csvFile << "Numer_Pokoju;Cena_Bazowa\n"; 
    for (const auto& room : system.getRoomManager().findAllRooms()) {
        csvFile << room->getRoomNumber() << ";"
                << room->getBasePrice() << "\n";
    }
    csvFile << "\n";

    csvFile << "TABELA_WYNAJMOW\n";
    csvFile << "Numer_Pokoju;ID_Klienta;Data_Rozpoczecia\n"; 
    for (const auto& rent : system.getRentManager().findAllRents()) {
        csvFile << rent->getRoom()->getRoomNumber() << ";"
                << rent->getClient()->getPersonalId() << ";"
                << ptime_to_string(rent->getBeginTime()) << "\n";
    }

    csvFile.close();
    std::cout << "Stan systemu zostal zapisany do pliku: " << filename << std::endl;
}

int main() {
    LogicContainer hotelSystem;
    std::string dbFile = "hotel_system_state.csv";

    std::cout << "--- START SYSTEMU ---\n";
    
    loadStateFromFile(hotelSystem, dbFile);

    if (hotelSystem.getClientManager().findAllClients().empty()) {
        std::cout << "System jest pusty. Generuje przykladowe dane testowe...\n";
        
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
    }

    std::cout << "Obecnie w systemie:\n"
              << "- Klientow: " << hotelSystem.getClientManager().findAllClients().size() << "\n"
              << "- Pokoi: " << hotelSystem.getRoomManager().findAllRooms().size() << "\n"
              << "- Wynajmow: " << hotelSystem.getRentManager().findAllRents().size() << "\n";

    saveStateToFile(hotelSystem, dbFile);

    std::cout << "--- ZAKONCZENIE DZIALANIA ---\n";
    return 0;
}