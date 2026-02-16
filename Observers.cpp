#include "Observers.hpp"
#include <iostream>
#include <fstream>

void Observable::addObserver(std::shared_ptr<Observer> observer) {
    observers.push_back(observer);
}

void Observable::notifyObservers(const std::string& message) {
    for (const auto& observer : observers) {
        if (observer) {
            observer->update(message);
        }
    }
}

void ConsoleObserver::update(const std::string& message) {
    std::cout << "[LOG] " << message << std::endl;
}

FileObserver::FileObserver(const std::string& filename) 
    : filename(filename) {
}

void FileObserver::update(const std::string& message) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << message << std::endl;
        file.close();
    }
}
