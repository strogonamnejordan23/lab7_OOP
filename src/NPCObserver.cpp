#include "../include/NPCObserver.h"
#include <iostream>
void ConsoleObserver::onBattleResult(const std::string &killer, const std::string &victim,
                                     const std::string &killerType, const std::string &victimType)
{
    std::cout << "[BATTLE] " << killerType << " " << killer << " killed "
              << victimType << " " << victim << "\n";
}

FileObserver::FileObserver(const std::string &filename) : filename(filename)
{
    logFile.open(filename, std::ios::app);
}

FileObserver::~FileObserver()
{
    if (logFile.is_open())
        logFile.close();
}

void FileObserver::onBattleResult(const std::string &killer, const std::string &victim,
                                  const std::string &killerType, const std::string &victimType)
{
    if (logFile.is_open())
    {
        logFile << killerType << " " << killer << " killed "
                << victimType << " " << victim << "\n";
    }
}

void ObserverManager::addObserver(std::shared_ptr<NPCObserver> observer)
{
    observers.push_back(observer);
}

void ObserverManager::removeObserver(std::shared_ptr<NPCObserver> observer)
{
    for (auto it = observers.begin(); it != observers.end(); ++it)
    {
        if (*it == observer)
        {
            observers.erase(it);
            break;
        }
    }
}

void ObserverManager::notifyObservers(const std::string &killer, const std::string &victim,
                                      const std::string &killerType, const std::string &victimType)
{
    for (auto &observer : observers)
    {
        observer->onBattleResult(killer, victim, killerType, victimType);
    }
}

size_t ObserverManager::getObserverCount() const
{
    return observers.size();
}