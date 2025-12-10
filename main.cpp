#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>
#include <mutex>
#include <atomic>
#include <queue>
#include <condition_variable>

const int MAP_WIDTH = 500;
const int MAP_HEIGHT = 500;
const int GAME_DURATION = 30;

enum class NPCType { 
    PRINCESS, DRAGON, KNIGHT, ORC, SQUIRREL, DRUID, ELF, BEAR, 
    BANDIT, WEREWOLF, TOAD, SLAVER, PEGASUS, BITTERN, DESMAN, BULL 
};

class NPC {
public:
    NPC(const std::string& name, int x, int y, int move_dist, int kill_dist) 
        : name(name), x(x), y(y), move_distance(move_dist), kill_distance(kill_dist), alive(true) {}
    virtual ~NPC() = default;

    virtual NPCType getType() const = 0;
    virtual void accept(class Visitor& visitor) = 0;

    std::string getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }
    bool isAlive() const { return alive; }
    void markDead() { alive = false; }
    int getMoveDistance() const { return move_distance; }
    int getKillDistance() const { return kill_distance; }

    double distanceTo(const NPC& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
    }

    void move() {
        if (!alive) return;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(-move_distance, move_distance);

        int new_x = x + dis(gen);
        int new_y = y + dis(gen);

        new_x = std::max(0, std::min(MAP_WIDTH, new_x));
        new_y = std::max(0, std::min(MAP_HEIGHT, new_y));

        x = new_x;
        y = new_y;
    }

private:
    std::string name;
    int x, y;
    int move_distance;
    int kill_distance;
    bool alive;
};

class Princess : public NPC {
public:
    Princess(const std::string& name, int x, int y) : NPC(name, x, y, 1, 1) {}
    NPCType getType() const override { return NPCType::PRINCESS; }
    void accept(Visitor& visitor) override;
};

class Dragon : public NPC {
public:
    Dragon(const std::string& name, int x, int y) : NPC(name, x, y, 50, 30) {}
    NPCType getType() const override { return NPCType::DRAGON; }
    void accept(Visitor& visitor) override;
};

class Knight : public NPC {
public:
    Knight(const std::string& name, int x, int y) : NPC(name, x, y, 30, 10) {}
    NPCType getType() const override { return NPCType::KNIGHT; }
    void accept(Visitor& visitor) override;
};

class Orc : public NPC {
public:
    Orc(const std::string& name, int x, int y) : NPC(name, x, y, 20, 10) {}
    NPCType getType() const override { return NPCType::ORC; }
    void accept(Visitor& visitor) override;
};

class Squirrel : public NPC {
public:
    Squirrel(const std::string& name, int x, int y) : NPC(name, x, y, 5, 5) {}
    NPCType getType() const override { return NPCType::SQUIRREL; }
    void accept(Visitor& visitor) override;
};

class Druid : public NPC {
public:
    Druid(const std::string& name, int x, int y) : NPC(name, x, y, 10, 10) {}
    NPCType getType() const override { return NPCType::DRUID; }
    void accept(Visitor& visitor) override;
};

class Elf : public NPC {
public:
    Elf(const std::string& name, int x, int y) : NPC(name, x, y, 10, 50) {}
    NPCType getType() const override { return NPCType::ELF; }
    void accept(Visitor& visitor) override;
};

class Bear : public NPC {
public:
    Bear(const std::string& name, int x, int y) : NPC(name, x, y, 5, 10) {}
    NPCType getType() const override { return NPCType::BEAR; }
    void accept(Visitor& visitor) override;
};

class Bandit : public NPC {
public:
    Bandit(const std::string& name, int x, int y) : NPC(name, x, y, 10, 10) {}
    NPCType getType() const override { return NPCType::BANDIT; }
    void accept(Visitor& visitor) override;
};

class Werewolf : public NPC {
public:
    Werewolf(const std::string& name, int x, int y) : NPC(name, x, y, 40, 5) {}
    NPCType getType() const override { return NPCType::WEREWOLF; }
    void accept(Visitor& visitor) override;
};

class Toad : public NPC {
public:
    Toad(const std::string& name, int x, int y) : NPC(name, x, y, 1, 10) {}
    NPCType getType() const override { return NPCType::TOAD; }
    void accept(Visitor& visitor) override;
};

class Slaver : public NPC {
public:
    Slaver(const std::string& name, int x, int y) : NPC(name, x, y, 10, 10) {}
    NPCType getType() const override { return NPCType::SLAVER; }
    void accept(Visitor& visitor) override;
};

class Pegasus : public NPC {
public:
    Pegasus(const std::string& name, int x, int y) : NPC(name, x, y, 30, 10) {}
    NPCType getType() const override { return NPCType::PEGASUS; }
    void accept(Visitor& visitor) override;
};

class Bittern : public NPC {
public:
    Bittern(const std::string& name, int x, int y) : NPC(name, x, y, 50, 10) {}
    NPCType getType() const override { return NPCType::BITTERN; }
    void accept(Visitor& visitor) override;
};

class Desman : public NPC {
public:
    Desman(const std::string& name, int x, int y) : NPC(name, x, y, 5, 20) {}
    NPCType getType() const override { return NPCType::DESMAN; }
    void accept(Visitor& visitor) override;
};

class Bull : public NPC {
public:
    Bull(const std::string& name, int x, int y) : NPC(name, x, y, 30, 10) {}
    NPCType getType() const override { return NPCType::BULL; }
    void accept(Visitor& visitor) override;
};

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onKill(const NPC& killer, const NPC& victim) = 0;
};

class ConsoleObserver : public Observer {
    std::mutex cout_mutex;
public:
    void onKill(const NPC& killer, const NPC& victim) override {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << killer.getName() << " убил(а) " << victim.getName() << std::endl;
    }
};

class FileObserver : public Observer {
    std::ofstream logFile;
    std::mutex file_mutex;
public:
    FileObserver() : logFile("log.txt", std::ios::app) {}
    void onKill(const NPC& killer, const NPC& victim) override {
        std::lock_guard<std::mutex> lock(file_mutex);
        if (logFile.is_open()) {
            logFile << killer.getName() << " killed " << victim.getName() << std::endl;
        }
    }
};

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Princess& princess) = 0;
    virtual void visit(Dragon& dragon) = 0;
    virtual void visit(Knight& knight) = 0;
    virtual void visit(Orc& orc) = 0;
    virtual void visit(Squirrel& squirrel) = 0;
    virtual void visit(Druid& druid) = 0;
    virtual void visit(Elf& elf) = 0;
    virtual void visit(Bear& bear) = 0;
    virtual void visit(Bandit& bandit) = 0;
    virtual void visit(Werewolf& werewolf) = 0;
    virtual void visit(Toad& toad) = 0;
    virtual void visit(Slaver& slaver) = 0;
    virtual void visit(Pegasus& pegasus) = 0;
    virtual void visit(Bittern& bittern) = 0;
    virtual void visit(Desman& desman) = 0;
    virtual void visit(Bull& bull) = 0;
};

class BattleVisitor : public Visitor {
    NPC* other;
    double range;
    Observer& observer;

    int rollDice() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 6);
        return dis(gen);
    }

public:
    BattleVisitor(double range, Observer& observer) : other(nullptr), range(range), observer(observer) {}

    void setOther(NPC* npc) { other = npc; }

    void visit(Princess& princess) override {
    }

    void visit(Dragon& dragon) override {
        if (other && other->isAlive() && dragon.distanceTo(*other) <= range) {
            if (other->getType() == NPCType::PRINCESS) {
                int attack = rollDice();
                int defense = rollDice();
                if (attack > defense) {
                    other->markDead();
                    observer.onKill(dragon, *other);
                }
            }
        }
    }

    void visit(Knight& knight) override {
        if (other && other->isAlive() && knight.distanceTo(*other) <= range) {
            if (other->getType() == NPCType::DRAGON) {
                int attack = rollDice();
                int defense = rollDice();
                if (attack > defense) {
                    other->markDead();
                    observer.onKill(knight, *other);
                }
            }
        }
    }

    void visit(Orc& orc) override {
        if (other && other->isAlive() && orc.distanceTo(*other) <= range) {
            if (other->getType() != NPCType::PRINCESS) {
                int attack = rollDice();
                int defense = rollDice();
                if (attack > defense) {
                    other->markDead();
                    observer.onKill(orc, *other);
                }
            }
        }
    }

    void visit(Squirrel& squirrel) override {
    }

    void visit(Druid& druid) override {}
    void visit(Elf& elf) override {}
    void visit(Bear& bear) override {}
    void visit(Bandit& bandit) override {}
    void visit(Werewolf& werewolf) override {}
    void visit(Toad& toad) override {}
    void visit(Slaver& slaver) override {}
    void visit(Pegasus& pegasus) override {}
    void visit(Bittern& bittern) override {}
    void visit(Desman& desman) override {}
    void visit(Bull& bull) override {}
};

void Princess::accept(Visitor& visitor) { visitor.visit(*this); }
void Dragon::accept(Visitor& visitor) { visitor.visit(*this); }
void Knight::accept(Visitor& visitor) { visitor.visit(*this); }
void Orc::accept(Visitor& visitor) { visitor.visit(*this); }
void Squirrel::accept(Visitor& visitor) { visitor.visit(*this); }
void Druid::accept(Visitor& visitor) { visitor.visit(*this); }
void Elf::accept(Visitor& visitor) { visitor.visit(*this); }
void Bear::accept(Visitor& visitor) { visitor.visit(*this); }
void Bandit::accept(Visitor& visitor) { visitor.visit(*this); }
void Werewolf::accept(Visitor& visitor) { visitor.visit(*this); }
void Toad::accept(Visitor& visitor) { visitor.visit(*this); }
void Slaver::accept(Visitor& visitor) { visitor.visit(*this); }
void Pegasus::accept(Visitor& visitor) { visitor.visit(*this); }
void Bittern::accept(Visitor& visitor) { visitor.visit(*this); }
void Desman::accept(Visitor& visitor) { visitor.visit(*this); }
void Bull::accept(Visitor& visitor) { visitor.visit(*this); }

class NPCFactory {
public:
    static std::unique_ptr<NPC> createNPC(NPCType type, const std::string& name, int x, int y) {
        switch (type) {
            case NPCType::PRINCESS: return std::unique_ptr<NPC>(new Princess(name, x, y));
            case NPCType::DRAGON: return std::unique_ptr<NPC>(new Dragon(name, x, y));
            case NPCType::KNIGHT: return std::unique_ptr<NPC>(new Knight(name, x, y));
            case NPCType::ORC: return std::unique_ptr<NPC>(new Orc(name, x, y));
            case NPCType::SQUIRREL: return std::unique_ptr<NPC>(new Squirrel(name, x, y));
            case NPCType::DRUID: return std::unique_ptr<NPC>(new Druid(name, x, y));
            case NPCType::ELF: return std::unique_ptr<NPC>(new Elf(name, x, y));
            case NPCType::BEAR: return std::unique_ptr<NPC>(new Bear(name, x, y));
            case NPCType::BANDIT: return std::unique_ptr<NPC>(new Bandit(name, x, y));
            case NPCType::WEREWOLF: return std::unique_ptr<NPC>(new Werewolf(name, x, y));
            case NPCType::TOAD: return std::unique_ptr<NPC>(new Toad(name, x, y));
            case NPCType::SLAVER: return std::unique_ptr<NPC>(new Slaver(name, x, y));
            case NPCType::PEGASUS: return std::unique_ptr<NPC>(new Pegasus(name, x, y));
            case NPCType::BITTERN: return std::unique_ptr<NPC>(new Bittern(name, x, y));
            case NPCType::DESMAN: return std::unique_ptr<NPC>(new Desman(name, x, y));
            case NPCType::BULL: return std::unique_ptr<NPC>(new Bull(name, x, y));
        }
        return nullptr;
    }

    static std::unique_ptr<NPC> loadFromStream(std::istream& in) {
        std::string typeStr, name;
        int x, y;
        if (in >> typeStr >> name >> x >> y) {
            NPCType type;
            if (typeStr == "PRINCESS") type = NPCType::PRINCESS;
            else if (typeStr == "DRAGON") type = NPCType::DRAGON;
            else if (typeStr == "KNIGHT") type = NPCType::KNIGHT;
            else if (typeStr == "ORC") type = NPCType::ORC;
            else if (typeStr == "SQUIRREL") type = NPCType::SQUIRREL;
            else if (typeStr == "DRUID") type = NPCType::DRUID;
            else if (typeStr == "ELF") type = NPCType::ELF;
            else if (typeStr == "BEAR") type = NPCType::BEAR;
            else if (typeStr == "BANDIT") type = NPCType::BANDIT;
            else if (typeStr == "WEREWOLF") type = NPCType::WEREWOLF;
            else if (typeStr == "TOAD") type = NPCType::TOAD;
            else if (typeStr == "SLAVER") type = NPCType::SLAVER;
            else if (typeStr == "PEGASUS") type = NPCType::PEGASUS;
            else if (typeStr == "BITTERN") type = NPCType::BITTERN;
            else if (typeStr == "DESMAN") type = NPCType::DESMAN;
            else if (typeStr == "BULL") type = NPCType::BULL;
            else return nullptr;

            if (x < 0 || x > MAP_WIDTH || y < 0 || y > MAP_HEIGHT) return nullptr;
            return createNPC(type, name, x, y);
        }
        return nullptr;
    }
};

class Dungeon {
    std::vector<std::unique_ptr<NPC>> npcs;
    mutable std::mutex npcs_mutex;
    ConsoleObserver consoleObserver;
    FileObserver fileObserver;
    
    std::atomic<bool> game_running{false};
    std::thread movement_thread;
    std::thread battle_thread;
    std::thread print_thread;
    
    std::queue<std::pair<NPC*, NPC*>> battle_queue;
    std::mutex battle_queue_mutex;
    std::condition_variable battle_cv;

    std::pair<int, int> getRandomCoordinates() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> x_dis(0, MAP_WIDTH);
        std::uniform_int_distribution<> y_dis(0, MAP_HEIGHT);
        return {x_dis(gen), y_dis(gen)};
    }

    void movementWorker() {
        while (game_running) {
            {
                std::lock_guard<std::mutex> lock(npcs_mutex);
                for (auto& npc : npcs) {
                    if (npc->isAlive()) {
                        npc->move();
                        
                        for (auto& other : npcs) {
                            if (other->isAlive() && npc.get() != other.get() && 
                                npc->distanceTo(*other) <= npc->getKillDistance()) {
                                std::lock_guard<std::mutex> battle_lock(battle_queue_mutex);
                                battle_queue.push({npc.get(), other.get()});
                                battle_cv.notify_one();
                            }
                        }
                    }
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void battleWorker() {
        BattleVisitor visitor(100, consoleObserver);
        while (game_running) {
            std::unique_lock<std::mutex> lock(battle_queue_mutex);
            battle_cv.wait_for(lock, std::chrono::milliseconds(100), 
                [this]() { return !battle_queue.empty() || !game_running; });
            
            while (!battle_queue.empty()) {
                auto battle = battle_queue.front();
                battle_queue.pop();
                lock.unlock();

                if (battle.first->isAlive() && battle.second->isAlive()) {
                    visitor.setOther(battle.second);
                    battle.first->accept(visitor);
                }

                lock.lock();
            }
        }
    }

    void printWorker() {
        auto start_time = std::chrono::steady_clock::now();
        while (game_running) {
            auto current_time = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(current_time - start_time).count();
            
            if (elapsed >= GAME_DURATION) {
                game_running = false;
                battle_cv.notify_all();
                break;
            }

            print();
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        std::cout << "\nИгра окончена" << std::endl;
        std::cout << "Выживших после " << GAME_DURATION << " секунд:" << std::endl;
        printSurvivors();
    }

public:
    Dungeon() = default;
    
    ~Dungeon() {
        stopGame();
    }

    void initializeGame() {
        // Создаем 50 случайных NPC
        std::vector<std::pair<NPCType, std::string>> npc_types = {
            {NPCType::PRINCESS, "Princess"}, {NPCType::DRAGON, "Dragon"}, 
            {NPCType::KNIGHT, "Knight"}, {NPCType::ORC, "Orc"}, 
            {NPCType::SQUIRREL, "Squirrel"}, {NPCType::DRUID, "Druid"},
            {NPCType::ELF, "Elf"}, {NPCType::BEAR, "Bear"},
            {NPCType::BANDIT, "Bandit"}, {NPCType::WEREWOLF, "Werewolf"},
            {NPCType::TOAD, "Toad"}, {NPCType::SLAVER, "Slaver"},
            {NPCType::PEGASUS, "Pegasus"}, {NPCType::BITTERN, "Bittern"},
            {NPCType::DESMAN, "Desman"}, {NPCType::BULL, "Bull"}
        };

        std::random_device rd;
        std::mt19937 gen(rd());
        
        for (int i = 0; i < 50; ++i) {
            auto type_index = std::uniform_int_distribution<>(0, npc_types.size() - 1)(gen);
            auto coords = getRandomCoordinates();
            std::string name = npc_types[type_index].second + "_" + std::to_string(i);
            addNPC(npc_types[type_index].first, name, coords.first, coords.second);
        }
    }

    void startGame() {
        game_running = true;
        movement_thread = std::thread(&Dungeon::movementWorker, this);
        battle_thread = std::thread(&Dungeon::battleWorker, this);
        print_thread = std::thread(&Dungeon::printWorker, this);
    }

    void stopGame() {
        game_running = false;
        battle_cv.notify_all();
        
        if (movement_thread.joinable()) movement_thread.join();
        if (battle_thread.joinable()) battle_thread.join();
        if (print_thread.joinable()) print_thread.join();
    }

    void addNPC(NPCType type, const std::string& name, int x, int y) {
        std::lock_guard<std::mutex> lock(npcs_mutex); // Заменили на lock_guard
        if (x < 0 || x > MAP_WIDTH || y < 0 || y > MAP_HEIGHT) {
            std::lock_guard<std::mutex> cout_lock(console_mutex());
            std::cout << "Координаты не правильные!" << std::endl;
            return;
        }
        npcs.push_back(NPCFactory::createNPC(type, name, x, y));
    }

    void print() const {
        std::lock_guard<std::mutex> lock(npcs_mutex);
        std::lock_guard<std::mutex> cout_lock(console_mutex());
        
        std::cout << "\n=== Карта ===" << std::endl;
        
        int alive_count = 0;
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                alive_count++;
            }
        }
        std::cout << "Живых НПС: " << alive_count << std::endl;
        
        for (const auto& npc : npcs) {
            if (!npc->isAlive()) continue;
            std::string typeStr;
            switch (npc->getType()) {
                case NPCType::PRINCESS: typeStr = "Princess"; break;
                case NPCType::DRAGON: typeStr = "Dragon"; break;
                case NPCType::KNIGHT: typeStr = "Knight"; break;
                case NPCType::ORC: typeStr = "Orc"; break;
                case NPCType::SQUIRREL: typeStr = "Squirrel"; break;
                case NPCType::DRUID: typeStr = "Druid"; break;
                case NPCType::ELF: typeStr = "Elf"; break;
                case NPCType::BEAR: typeStr = "Bear"; break;
                case NPCType::BANDIT: typeStr = "Bandit"; break;
                case NPCType::WEREWOLF: typeStr = "Werewolf"; break;
                case NPCType::TOAD: typeStr = "Toad"; break;
                case NPCType::SLAVER: typeStr = "Slaver"; break;
                case NPCType::PEGASUS: typeStr = "Pegasus"; break;
                case NPCType::BITTERN: typeStr = "Bittern"; break;
                case NPCType::DESMAN: typeStr = "Desman"; break;
                case NPCType::BULL: typeStr = "Bull"; break;
                default: typeStr = "Неизвестный"; break;
            }
            std::cout << typeStr << " " << npc->getName() << " at (" 
                      << npc->getX() << ", " << npc->getY() << ")" << std::endl;
        }
    }

    void printSurvivors() const {
        std::lock_guard<std::mutex> lock(npcs_mutex);
        int survivors = 0;
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                survivors++;
                std::string typeStr;
                switch (npc->getType()) {
                    case NPCType::PRINCESS: typeStr = "Princess"; break;
                    case NPCType::DRAGON: typeStr = "Dragon"; break;
                    case NPCType::KNIGHT: typeStr = "Knight"; break;
                    case NPCType::ORC: typeStr = "Orc"; break;
                    case NPCType::SQUIRREL: typeStr = "Squirrel"; break;
                    case NPCType::DRUID: typeStr = "Druid"; break;
                    case NPCType::ELF: typeStr = "Elf"; break;
                    case NPCType::BEAR: typeStr = "Bear"; break;
                    case NPCType::BANDIT: typeStr = "Bandit"; break;
                    case NPCType::WEREWOLF: typeStr = "Werewolf"; break;
                    case NPCType::TOAD: typeStr = "Toad"; break;
                    case NPCType::SLAVER: typeStr = "Slaver"; break;
                    case NPCType::PEGASUS: typeStr = "Pegasus"; break;
                    case NPCType::BITTERN: typeStr = "Bittern"; break;
                    case NPCType::DESMAN: typeStr = "Desman"; break;
                    case NPCType::BULL: typeStr = "Bull"; break;
                    default: typeStr = "Unknown"; break;
                }
                std::cout << typeStr << " " << npc->getName() << " at (" 
                          << npc->getX() << ", " << npc->getY() << ")" << std::endl;
            }
        }
        std::cout << "Total survivors: " << survivors << std::endl;
    }

    void saveToFile(const std::string& filename) const {
        std::lock_guard<std::mutex> lock(npcs_mutex);
        std::ofstream file(filename);
        for (const auto& npc : npcs) {
            if (!npc->isAlive()) continue;
            switch (npc->getType()) {
                case NPCType::PRINCESS: file << "PRINCESS "; break;
                case NPCType::DRAGON: file << "DRAGON "; break;
                case NPCType::KNIGHT: file << "KNIGHT "; break;
                case NPCType::ORC: file << "ORC "; break;
                case NPCType::SQUIRREL: file << "SQUIRREL "; break;
                case NPCType::DRUID: file << "DRUID "; break;
                case NPCType::ELF: file << "ELF "; break;
                case NPCType::BEAR: file << "BEAR "; break;
                case NPCType::BANDIT: file << "BANDIT "; break;
                case NPCType::WEREWOLF: file << "WEREWOLF "; break;
                case NPCType::TOAD: file << "TOAD "; break;
                case NPCType::SLAVER: file << "SLAVER "; break;
                case NPCType::PEGASUS: file << "PEGASUS "; break;
                case NPCType::BITTERN: file << "BITTERN "; break;
                case NPCType::DESMAN: file << "DESMAN "; break;
                case NPCType::BULL: file << "BULL "; break;
                default: continue;
            }
            file << npc->getName() << " " << npc->getX() << " " << npc->getY() << std::endl;
        }
    }

    void loadFromFile(const std::string& filename) {
        std::lock_guard<std::mutex> lock(npcs_mutex);
        std::ifstream file(filename);
        npcs.clear();
        std::unique_ptr<NPC> npc;
        while ((npc = NPCFactory::loadFromStream(file))) {
            npcs.push_back(std::move(npc));
        }
    }

    static std::mutex& console_mutex() {
        static std::mutex mutex;
        return mutex;
    }
};

int main() {
    Dungeon dungeon;
    
    dungeon.initializeGame();
    
    std::cout << "Начало!" << std::endl;
    std::cout << "Игра продлиться " << GAME_DURATION << " секунд." << std::endl;
    
    dungeon.startGame();
    
    std::this_thread::sleep_for(std::chrono::seconds(GAME_DURATION + 2));
    
    dungeon.stopGame();
    
    return 0;
}