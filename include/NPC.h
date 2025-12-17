#pragma once

#include <string>
#include <memory>
#include <mutex>
#include <iostream>

enum class NPCType {
    ORC,
    BEAR,
    SQUIRREL
};

class NPC {
protected:
    std::string name;
    int x, y;
    int max_hp, hp;
    bool alive;
    NPCType type;
    int move_distance;
    int attack_distance;
    mutable std::mutex mtx;
    
public:
    NPC(NPCType type, const std::string& name, int x, int y, int hp = 100);
    virtual ~NPC() = default;
    
    // Геттеры
    std::string getName() const;
    NPCType getType() const;
    int getX() const;
    int getY() const;
    int getHP() const;
    bool isAlive() const;
    int getMoveDistance() const;
    int getAttackDistance() const;
    
    // Сеттеры
    void setPosition(int new_x, int new_y);
    void takeDamage(int damage);
    void kill();
    
    // Движение
    void move(int max_x = 100, int max_y = 100);
    
    // Расстояния
    double distanceTo(const std::shared_ptr<NPC>& other) const;
    bool inAttackRange(const std::shared_ptr<NPC>& other) const;
    
    // Вывод
    virtual void print() const = 0;
};

class Orc : public NPC {
public:
    Orc(const std::string& name, int x, int y);
    void print() const override;
};

class Bear : public NPC {
public:
    Bear(const std::string& name, int x, int y);
    void print() const override;
};

class Squirrel : public NPC {
public:
    Squirrel(const std::string& name, int x, int y);
    void print() const override;
};

// Вспомогательные функции
std::string npcTypeToString(NPCType type);
NPCType stringToNPCType(const std::string& type_str);
std::shared_ptr<NPC> createNPC(NPCType type, const std::string& name, int x, int y);
std::shared_ptr<NPC> createNPC(const std::string& typeStr, const std::string& name, int x, int y);