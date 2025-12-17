#ifndef NPCOBSERVER_H
#define NPCOBSERVER_H

#include <string>
#include <memory>
#include <vector>
#include <fstream>

class NPCObserver
{
public:
    virtual ~NPCObserver() = default;
    virtual void onBattleResult(const std::string &killer, const std::string &victim,
                                const std::string &killerType, const std::string &victimType) = 0;
};

class ConsoleObserver : public NPCObserver
{
public:
    void onBattleResult(const std::string &killer, const std::string &victim,
                        const std::string &killerType, const std::string &victimType) override;
};

class FileObserver : public NPCObserver
{
private:
    std::string filename;
    std::ofstream logFile;

public:
    FileObserver(const std::string &filename = "log.txt");
    ~FileObserver();

    void onBattleResult(const std::string &killer, const std::string &victim,
                        const std::string &killerType, const std::string &victimType) override;
};

class ObserverManager
{
private:
    std::vector<std::shared_ptr<NPCObserver>> observers;

public:
    void addObserver(std::shared_ptr<NPCObserver> observer);
    void removeObserver(std::shared_ptr<NPCObserver> observer);
    void notifyObservers(const std::string &killer, const std::string &victim,
                         const std::string &killerType, const std::string &victimType);
    size_t getObserverCount() const;
};

#endif