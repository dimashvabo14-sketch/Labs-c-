#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

class Player {
private:
    int id;
    std::string name;
    std::string position;
    int age;
    int goals;
    double marketValue;

public:
    Player() : id(0), age(0), goals(0), marketValue(0.0) {}

    Player(int id, const std::string& name, const std::string& position,
           int age, int goals, double marketValue)
        : id(id), name(name), position(position),
          age(age), goals(goals), marketValue(marketValue) {}

    void print() const {
        std::cout << std::left
                  << std::setw(4) << id
                  << std::setw(22) << name
                  << std::setw(15) << position
                  << std::setw(6) << age
                  << std::setw(8) << goals
                  << std::fixed << std::setprecision(1) << marketValue << "M\n";
    }

    friend std::istream& operator>>(std::istream& in, Player& p) {
        std::cout << "Enter ID: ";
        while (!(in >> p.id)) {
            std::cout << "Invalid input. Enter a number for ID: ";
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Enter Name: ";
        std::getline(in, p.name);

        std::cout << "Enter Position: ";
        std::getline(in, p.position);

        std::cout << "Enter Age: ";
        while (!(in >> p.age)) {
            std::cout << "Invalid input. Enter a number for Age: ";
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Enter Goals: ";
        while (!(in >> p.goals)) {
            std::cout << "Invalid input. Enter a number for Goals: ";
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Enter Market Value (in millions, e.g. 45.5): ";
        while (!(in >> p.marketValue)) {
            std::cout << "Invalid input. Enter a valid number for Market Value: ";
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        return in;
    }

    friend std::ofstream& operator<<(std::ofstream& out, const Player& p) {
        out << p.id << ';'
            << p.name << ';'
            << p.position << ';'
            << p.age << ';'
            << p.goals << ';'
            << p.marketValue << '\n';
        return out;
    }

    friend std::ifstream& operator>>(std::ifstream& in, Player& p) {
        std::string line;
        if (!std::getline(in, line)) {
            return in;
        }
        if (line.empty()) {
            in.setstate(std::ios::failbit);
            return in;
        }

        std::vector<std::string> fields;
        std::size_t start = 0;
        std::size_t end = line.find(';');

        while (end != std::string::npos) {
            fields.push_back(line.substr(start, end - start));
            start = end + 1;
            end = line.find(';', start);
        }
        fields.push_back(line.substr(start));

        if (fields.size() != 6) {
            in.setstate(std::ios::failbit);
            return in;
        }

        p.id = std::stoi(fields[0]);
        p.name = fields[1];
        p.position = fields[2];
        p.age = std::stoi(fields[3]);
        p.goals = std::stoi(fields[4]);
        p.marketValue = std::stod(fields[5]);

        return in;
    }

    void writeBinary(std::ofstream& out) const {
        out.write(reinterpret_cast<const char*>(&id), sizeof(id));

        std::size_t nameLen = name.size();
        out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        out.write(name.data(), static_cast<std::streamsize>(nameLen));

        std::size_t posLen = position.size();
        out.write(reinterpret_cast<const char*>(&posLen), sizeof(posLen));
        out.write(position.data(), static_cast<std::streamsize>(posLen));

        out.write(reinterpret_cast<const char*>(&age), sizeof(age));
        out.write(reinterpret_cast<const char*>(&goals), sizeof(goals));
        out.write(reinterpret_cast<const char*>(&marketValue), sizeof(marketValue));
    }

    bool readBinary(std::ifstream& in) {
        if (!in.read(reinterpret_cast<char*>(&id), sizeof(id))) {
            return false;
        }

        std::size_t nameLen = 0;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        name.resize(nameLen);
        in.read(&name[0], static_cast<std::streamsize>(nameLen));

        std::size_t posLen = 0;
        in.read(reinterpret_cast<char*>(&posLen), sizeof(posLen));
        position.resize(posLen);
        in.read(&position[0], static_cast<std::streamsize>(posLen));

        in.read(reinterpret_cast<char*>(&age), sizeof(age));
        in.read(reinterpret_cast<char*>(&goals), sizeof(goals));
        in.read(reinterpret_cast<char*>(&marketValue), sizeof(marketValue));

        return static_cast<bool>(in);
    }
};

void addPlayersManually(std::vector<Player>& squad) {
    char choice;
    std::cout << "Do you want to add new players manually? (y/n): ";
    std::cin >> choice;

    while (choice == 'y' || choice == 'Y') {
        std::cout << "\n--- Adding new player ---\n";
        Player newPlayer;
        std::cin >> newPlayer; 
        squad.push_back(newPlayer);

        std::cout << "\nAdd another player? (y/n): ";
        std::cin >> choice;
    }
}

void saveToTextFile(const std::string& filename, const std::vector<Player>& squad) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error opening text file for writing: " << filename << '\n';
        return;
    }
    for (const auto& player : squad) {
        out << player;
    }
}

std::vector<Player> loadFromTextFile(const std::string& filename) {
    std::vector<Player> squad;
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error opening text file for reading: " << filename << '\n';
        return squad;
    }
    Player temp;
    while (in >> temp) {
        squad.push_back(temp);
    }
    return squad;
}

void saveToBinaryFile(const std::string& filename, const std::vector<Player>& squad) {
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Error opening binary file for writing: " << filename << '\n';
        return;
    }
    for (const auto& player : squad) {
        player.writeBinary(out);
    }
}

std::vector<Player> loadFromBinaryFile(const std::string& filename) {
    std::vector<Player> squad;
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error opening binary file for reading: " << filename << '\n';
        return squad;
    }
    Player temp;
    while (temp.readBinary(in)) {
        squad.push_back(temp);
    }
    return squad;
}

void printTable(const std::string& title, const std::vector<Player>& squad) {
    std::cout << "\n=== " << title << " (" << squad.size() << " records) ===\n";
    std::cout << std::left
              << std::setw(4) << "ID"
              << std::setw(22) << "Name"
              << std::setw(15) << "Position"
              << std::setw(6) << "Age"
              << std::setw(8) << "Goals"
              << "Value\n";
    std::cout << std::string(62, '-') << '\n';
    for (const auto& player : squad) {
        player.print();
    }
}

int main() {
    std::vector<Player> initialSquad = {
        {1, "Thibaut Courtois", "Goalkeeper", 32, 0, 25.0},
        {2, "Dani Carvajal", "Defender", 32, 6, 12.0},
        {3, "Eder Militao", "Defender", 26, 2, 60.0},
        {4, "Antonio Rudiger", "Defender", 31, 3, 25.0},
        {5, "Jude Bellingham", "Midfielder", 21, 23, 180.0},
        {6, "Federico Valverde", "Midfielder", 26, 5, 130.0},
        {7, "Vinicius Junior", "Forward", 24, 24, 200.0},
        {8, "Eduardo Camavinga", "Midfielder", 22, 1, 100.0},
        {9, "Kylian Mbappe", "Forward", 25, 31, 180.0},
        {10, "Luka Modric", "Midfielder", 39, 2, 6.0}
    };

    addPlayersManually(initialSquad);

    const std::string textFile = "players.txt";
    const std::string binFile = "players.bin";

    saveToTextFile(textFile, initialSquad);
    saveToBinaryFile(binFile, initialSquad);

    std::vector<Player> fromText = loadFromTextFile(textFile);
    std::vector<Player> fromBin = loadFromBinaryFile(binFile);

    printTable("Loaded from text file", fromText);
    printTable("Loaded from binary file", fromBin);

    return 0;
}