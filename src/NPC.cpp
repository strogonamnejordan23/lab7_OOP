#include "../include/NPC.h"
#include <random>
#include <cmath>

// ==================== БАЗОВЫЙ КЛАСС NPC ====================

NPC::NPC(NPCType type, const std::string& name, int x, int y, int hp)
    : type(type), name(name), x(x), y(y), max_hp(hp), hp(hp), alive(true) {
    
    // Устанавливаем параметры из таблицы задания
    switch (type) {
        case NPCType::ORC:
            move_distance = 20;
            attack_distance = 10;
            break;
        case NPCType::BEAR:
            move_distance = 5;
            attack_distance = 10;
            break;
        case NPCType::SQUIRREL:
            move_distance = 5;
            attack_distance = 5;
            break;
    }
}

// Геттеры
std::string NPC::getName() const {
    std::lock_guard<std::mutex> lock(mtx);
    return name;
}

NPCType NPC::getType() const {
    std::lock_guard<std::mutex> lock(mtx);
    return type;
}

int NPC::getX() const {
    std::lock_guard<std::mutex> lock(mtx);
    return x;
}

int NPC::getY() const {
    std::lock_guard<std::mutex> lock(mtx);
    return y;
}

int NPC::getHP() const {
    std::lock_guard<std::mutex> lock(mtx);
    return hp;
}

bool NPC::isAlive() const {
    std::lock_guard<std::mutex> lock(mtx);
    return alive;
}

int NPC::getMoveDistance() const {
    std::lock_guard<std::mutex> lock(mtx);
    return move_distance;
}

int NPC::getAttackDistance() const {
    std::lock_guard<std::mutex> lock(mtx);
    return attack_distance;
}

// Сеттеры
void NPC::setPosition(int new_x, int new_y) {
    std::lock_guard<std::mutex> lock(mtx);
    x = new_x;
    y = new_y;
}

void NPC::takeDamage(int damage) {
    std::lock_guard<std::mutex> lock(mtx);
    hp -= damage;
    if (hp <= 0) {
        hp = 0;
        alive = false;
    }
}

void NPC::kill() {
    std::lock_guard<std::mutex> lock(mtx);
    hp = 0;
    alive = false;
}

void NPC::move(int max_x, int max_y) {
    std::lock_guard<std::mutex> lock(mtx);
    if (!alive) return;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(-move_distance, move_distance);
    
    int new_x = x + dis(gen);
    int new_y = y + dis(gen);
    
    // Границы карты
    if (new_x < 0) new_x = 0;
    if (new_x >= max_x) new_x = max_x - 1;
    if (new_y < 0) new_y = 0;
    if (new_y >= max_y) new_y = max_y - 1;
    
    x = new_x;
    y = new_y;
}

double NPC::distanceTo(const std::shared_ptr<NPC>& other) const {
    std::lock_guard<std::mutex> lock(mtx);
    if (!other) return 0;
    
    int other_x = other->getX();
    int other_y = other->getY();
    
    return std::sqrt(std::pow(other_x - x, 2) + std::pow(other_y - y, 2));
}

bool NPC::inAttackRange(const std::shared_ptr<NPC>& other) const {
    return distanceTo(other) <= attack_distance;
}

// ==================== КОНКРЕТНЫЕ КЛАССЫ ====================

Orc::Orc(const std::string& name, int x, int y) : NPC(NPCType::ORC, name, x, y) {}

void Orc::print() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "Orc " << name << " at (" << x << "," << y << ") HP: " << hp;
    if (!alive) std::cout << " [DEAD]";
    std::cout << std::endl;
}

Bear::Bear(const std::string& name, int x, int y) : NPC(NPCType::BEAR, name, x, y) {}

void Bear::print() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "Bear " << name << " at (" << x << "," << y << ") HP: " << hp;
    if (!alive) std::cout << " [DEAD]";
    std::cout << std::endl;
}

Squirrel::Squirrel(const std::string& name, int x, int y) : NPC(NPCType::SQUIRREL, name, x, y) {}

void Squirrel::print() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "Squirrel " << name << " at (" << x << "," << y << ") HP: " << hp;
    if (!alive) std::cout << " [DEAD]";
    std::cout << std::endl;
}

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

std::string npcTypeToString(NPCType type) {
    switch (type) {
        case NPCType::ORC: return "Orc";
        case NPCType::BEAR: return "Bear";
        case NPCType::SQUIRREL: return "Squirrel";
        default: return "Unknown";
    }
}

NPCType stringToNPCType(const std::string& type_str) {
    if (type_str == "orc" || type_str == "Orc") return NPCType::ORC;
    if (type_str == "bear" || type_str == "Bear") return NPCType::BEAR;
    if (type_str == "squirrel" || type_str == "Squirrel") return NPCType::SQUIRREL;
    return NPCType::ORC;
}

std::shared_ptr<NPC> createNPC(NPCType type, const std::string& name, int x, int y) {
    switch (type) {
        case NPCType::ORC: return std::make_shared<Orc>(name, x, y);
        case NPCType::BEAR: return std::make_shared<Bear>(name, x, y);
        case NPCType::SQUIRREL: return std::make_shared<Squirrel>(name, x, y);
        default: return nullptr;
    }
}

std::shared_ptr<NPC> createNPC(const std::string& typeStr, const std::string& name, int x, int y) {
    NPCType type = stringToNPCType(typeStr);
    return createNPC(type, name, x, y);
}