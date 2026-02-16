#ifndef OBSERVERS_HPP
#define OBSERVERS_HPP

#include <string>
#include <memory>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Observable {
protected:
    std::vector<std::shared_ptr<Observer>> observers;
public:
    virtual ~Observable() = default;
    
    void addObserver(std::shared_ptr<Observer> observer);
    void notifyObservers(const std::string& message);
};

class ConsoleObserver : public Observer {
public:
    void update(const std::string& message) override;
};

class FileObserver : public Observer {
private:
    std::string filename;
public:
    FileObserver(const std::string& filename = "log.txt");
    void update(const std::string& message) override;
};

#endif
