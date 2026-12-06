#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

static bool validText(const std::string& value)
{
	return !value.empty() && value.size() <= 255
		&& value.find_first_not_of(" \t") != std::string::npos
		&& value.find_first_of("|\r\n") == std::string::npos;
}

class Player
{
private:
	std::uint16_t number_;
	std::string name_;
	std::string position_;
	std::uint8_t age_;
	std::uint16_t goals_;

public:
	Player() : number_(0), age_(0), goals_(0) {}

	Player(std::uint16_t number, std::string name, std::string position,
		std::uint8_t age, std::uint16_t goals)
		: number_(number), name_(std::move(name)),
		  position_(std::move(position)), age_(age), goals_(goals)
	{
		if (number_ < 1 || number_ > 99 || !validText(name_)
			|| !validText(position_) || age_ < 15 || age_ > 50 || goals_ > 1000)
			throw std::invalid_argument("Некорректные данные игрока");
	}

	std::uint16_t number() const { return number_; }
	const std::string& name() const { return name_; }
	const std::string& position() const { return position_; }
	std::uint8_t age() const { return age_; }
	std::uint16_t goals() const { return goals_; }

	bool operator==(const Player& other) const
	{
		return number_ == other.number_ && name_ == other.name_
			&& position_ == other.position_ && age_ == other.age_
			&& goals_ == other.goals_;
	}

	friend std::ostream& operator<<(std::ostream& out, const Player& player);
	friend std::istream& operator>>(std::istream& in, Player& player);
};

static bool parseNumber(const std::string& text, unsigned long max,
	unsigned long& result)
{
	if (text.empty())
		return false;
	result = 0;
	for (char ch : text)
	{
		if (ch < '0' || ch > '9')
			return false;
		const unsigned long digit = static_cast<unsigned long>(ch - '0');
		if (digit > max || result > (max - digit) / 10)
			return false;
		result = result * 10 + digit;
	}
	return true;
}

std::ostream& operator<<(std::ostream& out, const Player& player)
{
	return out << player.number_ << '|' << player.name_ << '|'
		<< player.position_ << '|' << static_cast<unsigned int>(player.age_)
		<< '|' << player.goals_;
}

std::istream& operator>>(std::istream& in, Player& player)
{
	std::string line;
	if (!std::getline(in, line))
		return in;

	std::istringstream row(line);
	std::vector<std::string> fields;
	std::string field;
	while (std::getline(row, field, '|'))
		fields.push_back(field);

	unsigned long number = 0, age = 0, goals = 0;
	if (fields.size() != 5 || !parseNumber(fields[0], 99, number)
		|| !parseNumber(fields[3], 50, age)
		|| !parseNumber(fields[4], 1000, goals))
	{
		in.setstate(std::ios::failbit);
		return in;
	}

	try
	{
		player = Player(static_cast<std::uint16_t>(number), fields[1],
			fields[2], static_cast<std::uint8_t>(age),
			static_cast<std::uint16_t>(goals));
	}
	catch (const std::invalid_argument&)
	{
		in.setstate(std::ios::failbit);
	}
	return in;
}

static void writeUInt16(std::ostream& out, std::uint16_t value)
{
	out.put(static_cast<char>(value & 0xFF));
	out.put(static_cast<char>(value >> 8));
}

static std::uint16_t readUInt16(std::istream& in)
{
	unsigned char bytes[2];
	in.read(reinterpret_cast<char*>(bytes), 2);
	if (!in)
		throw std::runtime_error("Поврежден бинарный файл");
	return static_cast<std::uint16_t>(bytes[0])
		| static_cast<std::uint16_t>(bytes[1] << 8);
}

static void writeBinaryPlayer(std::ostream& out, const Player& player)
{
	writeUInt16(out, player.number());
	writeUInt16(out, static_cast<std::uint16_t>(player.name().size()));
	out.write(player.name().data(), player.name().size());
	writeUInt16(out, static_cast<std::uint16_t>(player.position().size()));
	out.write(player.position().data(), player.position().size());
	out.put(static_cast<char>(player.age()));
	writeUInt16(out, player.goals());
}

static std::string readString(std::istream& in)
{
	const std::uint16_t size = readUInt16(in);
	if (size > 255)
		throw std::runtime_error("Слишком длинное поле в бинарном файле");
	std::string value(size, '\0');
	if (size)
		in.read(&value[0], size);
	if (!in)
		throw std::runtime_error("Поврежден бинарный файл");
	return value;
}

static Player readBinaryPlayer(std::istream& in)
{
	const std::uint16_t number = readUInt16(in);
	std::string name = readString(in);
	std::string position = readString(in);
	char age = 0;
	if (!in.get(age))
		throw std::runtime_error("Поврежден бинарный файл");
	return Player(number, std::move(name), std::move(position),
		static_cast<std::uint8_t>(static_cast<unsigned char>(age)),
		readUInt16(in));
}

static std::vector<Player> demoPlayers()
{
	return {
		{1, "Иван Петров", "Вратарь", 29, 0},
		{2, "Алексей Смирнов", "Защитник", 25, 2},
		{3, "Дмитрий Волков", "Защитник", 28, 1},
		{4, "Максим Соколов", "Защитник", 23, 3},
		{5, "Артем Кузнецов", "Защитник", 27, 4},
		{6, "Никита Попов", "Полузащитник", 24, 8},
		{7, "Егор Лебедев", "Полузащитник", 26, 6},
		{8, "Илья Новиков", "Полузащитник", 22, 5},
		{9, "Михаил Морозов", "Нападающий", 30, 14},
		{10, "Кирилл Федоров", "Нападающий", 21, 11}
	};
}

static void saveText(const std::string& file, const std::vector<Player>& players,
	bool append = false)
{
	std::ofstream out(file, append ? std::ios::app : std::ios::trunc);
	if (!out)
		throw std::runtime_error("Не удалось открыть " + file);
	for (const Player& player : players)
		out << player << '\n';
	out.flush();
	if (!out)
		throw std::runtime_error("Ошибка записи в " + file);
}

static void saveBinary(const std::string& file,
	const std::vector<Player>& players, bool append = false)
{
	std::ofstream out(file, std::ios::binary
		| (append ? std::ios::app : std::ios::trunc));
	if (!out)
		throw std::runtime_error("Не удалось открыть " + file);
	for (const Player& player : players)
		writeBinaryPlayer(out, player);
	out.flush();
	if (!out)
		throw std::runtime_error("Ошибка записи в " + file);
}

static std::vector<Player> readText(const std::string& file)
{
	std::ifstream in(file);
	if (!in)
		throw std::runtime_error("Не удалось открыть " + file);
	std::vector<Player> players;
	std::string line;
	while (std::getline(in, line))
	{
		if (!line.empty() && line.back() == '\r')
			line.pop_back();
		std::istringstream row(line);
		Player player;
		if (!(row >> player))
			throw std::runtime_error("Ошибка формата в " + file);
		players.push_back(player);
	}
	if (in.bad())
		throw std::runtime_error("Ошибка чтения " + file);
	return players;
}

static std::vector<Player> readBinary(const std::string& file)
{
	std::ifstream in(file, std::ios::binary);
	if (!in)
		throw std::runtime_error("Не удалось открыть " + file);
	std::vector<Player> players;
	while (in.peek() != std::char_traits<char>::eof())
	{
		try
		{
			players.push_back(readBinaryPlayer(in));
		}
		catch (const std::invalid_argument&)
		{
			throw std::runtime_error("Некорректная запись в " + file);
		}
	}
	if (in.bad())
		throw std::runtime_error("Ошибка чтения " + file);
	return players;
}

static void prepareFiles(const std::string& textFile,
	const std::string& binaryFile)
{
	const bool textExists = static_cast<bool>(std::ifstream(textFile));
	const bool binaryExists = static_cast<bool>(
		std::ifstream(binaryFile, std::ios::binary));
	if (!textExists && !binaryExists)
	{
		const std::vector<Player> players = demoPlayers();
		saveText(textFile, players);
		saveBinary(binaryFile, players);
	}
	else if (textExists != binaryExists)
		throw std::runtime_error("Не найден один из файлов с данными");

	const std::vector<Player> text = readText(textFile);
	const std::vector<Player> binary = readBinary(binaryFile);
	if (text.size() < 10 || text != binary)
		throw std::runtime_error("Проверьте содержимое файлов с данными");
}

static bool readNumber(const std::string& prompt, unsigned long min,
	unsigned long max, unsigned long& value)
{
	std::string line;
	while (std::cout << prompt, std::getline(std::cin, line))
	{
		if (!line.empty() && line.back() == '\r')
			line.pop_back();
		if (parseNumber(line, max, value) && value >= min)
			return true;
		std::cout << "Введите целое число от " << min << " до " << max << ".\n";
	}
	return false;
}

static bool readText(const std::string& prompt, std::string& value)
{
	while (std::cout << prompt, std::getline(std::cin, value))
	{
		if (!value.empty() && value.back() == '\r')
			value.pop_back();
		if (validText(value))
			return true;
		std::cout << "Поле пустое, длиннее 255 байт или содержит '|'.\n";
	}
	return false;
}

static bool addPlayer(const std::string& textFile,
	const std::string& binaryFile)
{
	const std::vector<Player> players = readText(textFile);
	if (players != readBinary(binaryFile))
		throw std::runtime_error("Файлы содержат разные данные");

	unsigned long number = 0;
	while (true)
	{
		if (!readNumber("Номер игрока (1-99): ", 1, 99, number))
			return false;
		bool numberIsTaken = false;
		for (const Player& player : players)
		{
			if (player.number() == number)
			{
				numberIsTaken = true;
				break;
			}
		}
		if (!numberIsTaken)
			break;
		std::cout << "Этот номер уже занят.\n";
	}

	std::string name, position;
	unsigned long age = 0, goals = 0;
	if (!readText("Имя: ", name) || !readText("Позиция: ", position)
		|| !readNumber("Возраст (15-50): ", 15, 50, age)
		|| !readNumber("Голы (0-1000): ", 0, 1000, goals))
		return false;

	std::vector<Player> added = {{static_cast<std::uint16_t>(number), name,
		position, static_cast<std::uint8_t>(age),
		static_cast<std::uint16_t>(goals)}};
	saveText(textFile, added, true);
	saveBinary(binaryFile, added, true);
	std::cout << "Игрок добавлен в текстовый и бинарный файлы.\n";
	return true;
}

static void showPlayers(const std::string& title,
	const std::vector<Player>& players)
{
	std::cout << '\n' << title << "\nНомер | Имя | Позиция | Возраст | Голы\n";
	for (const Player& player : players)
		std::cout << player << '\n';
}

int main()
{
	try
	{
		const std::string textFile = "football_players.txt";
		const std::string binaryFile = "football_players.bin";
		prepareFiles(textFile, binaryFile);

		unsigned long choice = 0;
		while (true)
		{
			std::cout << "\n Футбольный клуб \n"
				<< "1. Показать текстовый файл\n"
				<< "2. Показать бинарный файл\n"
				<< "3. Добавить игрока в оба файла\n"
				<< "0. Выход\n";
			if (!readNumber("Ваш выбор: ", 0, 3, choice))
				break;
			if (choice == 0)
				break;
			if (choice == 1)
				showPlayers("Текстовый файл:", readText(textFile));
			else if (choice == 2)
				showPlayers("Бинарный файл:", readBinary(binaryFile));
			else if (!addPlayer(textFile, binaryFile))
				break;
		}
	}
	catch (const std::exception& error)
	{
		std::cerr << "Ошибка: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
