#include <algorithm>
#include <deque>
#include <iostream>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <string>

namespace LabAlgorithms
{
	template <typename Iter, typename Predicate>
	Iter find_if(Iter first, Iter last, Predicate pred)
	{
		while (first != last)
		{
			if (pred(*first))
				return first;
			++first;
		}
		return last;
	}
}

int readInt(const std::string& prompt)
{
	std::cout << prompt;
	int val;
	if (!(std::cin >> val))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		throw std::invalid_argument("Некорректный ввод целого числа");
	}
	return val;
}

void printDeque(const std::deque<int>& dq)
{
	if (dq.empty())
	{
		std::cout << "Очередь пуста.\n";
		return;
	}
	std::cout << "Deque (" << dq.size() << "): ";
	std::copy(dq.begin(), dq.end(), std::ostream_iterator<int>(std::cout, " "));
	std::cout << '\n';
}

int main()
{
	std::deque<int> dq;

	while (true)
	{
		std::cout << "\n Меню \n"
			<< "1. Добавить в начало (push_front)    2. Добавить в конец (push_back)\n"
			<< "3. Удалить с начала (pop_front)      4. Удалить с конца (pop_back)\n"
			<< "5. Изменить по индексу (at)          6. Вставить по позиции (insert)\n"
			<< "7. Удалить по позиции (erase)        8. Сортировка (std::sort)\n"
			<< "9. Поиск значения (std::find)        10. Поиск > X \n"
			<< "11. Подсчёт чётных (std::count_if)   12. Увеличить все на +1 (std::for_each)\n"
			<< "13. Вывести (copy + reverse)         14. Очистить (clear)\n"
			<< "0. Выход\n";

		try
		{
			int cmd = readInt("Выбор: ");
			if (cmd == 0)
				break;

			switch (cmd)
			{
			case 1:
				dq.push_front(readInt("Значение: "));
				break;
			case 2:
				dq.push_back(readInt("Значение: "));
				break;
			case 3:
				if (dq.empty())
					throw std::out_of_range("Очередь пуста");
				std::cout << "Удалено с начала: " << dq.front() << '\n';
				dq.pop_front();
				break;
			case 4:
				if (dq.empty())
					throw std::out_of_range("Очередь пуста");
				std::cout << "Удалено с конца: " << dq.back() << '\n';
				dq.pop_back();
				break;
			case 5:
			{
				int idx = readInt("Индекс: ");
				int val = readInt("Новое значение: ");
				dq.at(idx) = val; 
				break;
			}
			case 6:
			{
				int idx = readInt("Позиция вставки (0.." + std::to_string(dq.size()) + "): ");
				if (idx < 0 || static_cast<size_t>(idx) > dq.size())
					throw std::out_of_range("Неверная позиция вставки");
				int val = readInt("Значение: ");
				dq.insert(dq.begin() + idx, val);
				break;
			}
			case 7:
			{
				int idx = readInt("Позиция удаления: ");
				if (idx < 0 || static_cast<size_t>(idx) >= dq.size())
					throw std::out_of_range("Неверная позиция удаления");
				dq.erase(dq.begin() + idx);
				break;
			}
			case 8:
				std::sort(dq.begin(), dq.end());
				std::cout << "Отсортировано по возрастанию.\n";
				break;
			case 9:
			{
				int target = readInt("Искомое значение: ");
				auto it = std::find(dq.begin(), dq.end(), target);
				if (it != dq.end())
					std::cout << "Найдено на позиции: " << std::distance(dq.begin(), it) << '\n';
				else
					std::cout << "Элемент не найден.\n";
				break;
			}
			case 10:
			{
				int limit = readInt("Найти первый элемент > ");
				auto it = LabAlgorithms::find_if(dq.rbegin(), dq.rend(),
					[limit](int x) { return x > limit; });
				if (it != dq.rend())
					std::cout << "Найден элемент " << *it
						<< " на позиции " << std::distance(dq.rbegin(), it) << '\n';
				else
					std::cout << "Подходящий элемент не найден.\n";
				break;
			}
			case 11:
			{
				auto evenCount = std::count_if(dq.begin(), dq.end(),
					[](int x) { return x % 2 == 0; });
				std::cout << "Количество чётных элементов: " << evenCount << '\n';
				break;
			}
			case 12:
				std::for_each(dq.begin(), dq.end(), [](int& x) { x += 1; });
				std::cout << "Все элементы увеличены на 1.\n";
				break;
			case 13:
				printDeque(dq);
				if (!dq.empty())
				{
					std::cout << "В обратном порядке (rbegin -> rend): ";
					for (auto rit = dq.rbegin(); rit != dq.rend(); ++rit)
						std::cout << *rit << ' ';
					std::cout << '\n';
				}
				break;
			case 14:
				dq.clear();
				std::cout << "Контейнер очищен.\n";
				break;
			default:
				std::cout << "Неизвестная команда.\n";
			}
		}
		catch (const std::exception& e)
		{
			std::cout << "Ошибка: " << e.what() << '\n';
		}
	}
	return 0;
}