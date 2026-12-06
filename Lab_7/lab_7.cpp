#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

class ListExp : public std::exception
{
	std::string msg_;
public:
	explicit ListExp(const std::string& msg) : msg_(msg) {}
	const char* what() const noexcept override { return msg_.c_str(); }
};

template <typename T>
struct ListNode
{
	T data;
	ListNode* prev;
	ListNode* next;
	explicit ListNode(const T& val) : data(val), prev(nullptr), next(nullptr) {}
};

template <typename T>
class List
{
private:
	ListNode<T>* head_ = nullptr; // первый
	ListNode<T>* tail_ = nullptr; // последний
	size_t size_ = 0;

public:
	class Iterator
	{
		friend class List<T>;
		ListNode<T>* node_;
		ListNode<T>* tail_;

		Iterator(ListNode<T>* node, ListNode<T>* tail) noexcept
			: node_(node), tail_(tail) {}

	public:
		Iterator() noexcept : node_(nullptr), tail_(nullptr) {}

		T& operator*() const
		{
			if (!node_)
				throw ListExp("Разыменование пустого итератора (end)");
			return node_->data;
		}

		Iterator& operator++()
		{
			if (!node_)
				throw ListExp("Выход итератора за правую границу");
			node_ = node_->next;
			return *this;
		}

		Iterator& operator--()
		{
			if (!node_)
			{
				if (!tail_)
					throw ListExp("Список пуст");
				node_ = tail_;
				return *this;
			}
			if (!node_->prev)
				throw ListExp("Выход итератора за левую границу");
			node_ = node_->prev;
			return *this;
		}

		bool operator==(const Iterator& other) const noexcept { return node_ == other.node_; }
		bool operator!=(const Iterator& other) const noexcept { return node_ != other.node_; }
	};

	List() = default;
	~List() { clear(); }

	List(const List& other)
	{
		for (ListNode<T>* cur = other.head_; cur; cur = cur->next)
			push_back(cur->data);
	}

	List& operator=(List other) noexcept
	{
		std::swap(head_, other.head_);
		std::swap(tail_, other.tail_);
		std::swap(size_, other.size_);
		return *this;
	}

	Iterator begin() const noexcept { return Iterator(head_, tail_); }
	Iterator end() const noexcept { return Iterator(nullptr, tail_); }

	void push_front(const T& value)
	{
		auto* node = new ListNode<T>(value);
		node->next = head_;
		if (head_)
			head_->prev = node;
		else
			tail_ = node;
		head_ = node;
		++size_;
	}

	void push_back(const T& value)
	{
		auto* node = new ListNode<T>(value);
		node->prev = tail_;
		if (tail_)
			tail_->next = node;
		else
			head_ = node;
		tail_ = node;
		++size_;
	}

	Iterator insert(Iterator pos, const T& value)
	{
		if (pos.node_ == head_)
		{
			push_front(value);
			return begin();
		}
		if (!pos.node_)
		{
			push_back(value);
			return Iterator(tail_, tail_);
		}
		auto* node = new ListNode<T>(value);
		node->prev = pos.node_->prev;
		node->next = pos.node_;
		pos.node_->prev->next = node;
		pos.node_->prev = node;
		++size_;
		return Iterator(node, tail_);
	}

	Iterator erase(Iterator pos)
	{
		if (!pos.node_)
			throw ListExp("Невозможно удалить элемент по недействительному итератору");

		ListNode<T>* target = pos.node_;
		ListNode<T>* nextNode = target->next;

		if (target->prev)
			target->prev->next = target->next;
		else
			head_ = target->next;

		if (target->next)
			target->next->prev = target->prev;
		else
			tail_ = target->prev;

		delete target;
		--size_;
		return Iterator(nextNode, tail_);
	}

	void clear() noexcept
	{
		while (head_)
		{
			ListNode<T>* next = head_->next;
			delete head_;
			head_ = next;
		}
		tail_ = nullptr;
		size_ = 0;
	}

	size_t size() const noexcept { return size_; }
	bool empty() const noexcept { return size_ == 0; }

	template <typename Iter, typename Predicate>
	static Iter find_if(Iter first, Iter last, Predicate pred)
	{
		while (first != last)
		{
			if (pred(*first))
				return first;
			++first;
		}
		return last;
	}
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const List<T>& list)
{
	out << "[";
	bool first = true;
	for (auto it = list.begin(); it != list.end(); ++it)
	{
		if (!first)
			out << ", ";
		out << *it;
		first = false;
	}
	return out << "]";
}

int readInt(const std::string& prompt)
{
	std::cout << prompt;
	int val;
	if (!(std::cin >> val))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		throw ListExp("Некорректный ввод числа");
	}
	return val;
}

int main()
{
	List<int> list;
	List<int>::Iterator it = list.begin();

	while (true)
	{
		std::cout << "\n1. Добавить в начало   2. Добавить в конец   3. Вставить перед итератором\n"
			<< "4. Удалить по итератору 5. Значение (*it)     6. Изменить (*it)\n"
			<< "7. Вперёд (++it)        8. Назад (--it)       9. В начало (begin)\n"
			<< "10. Поиск по значению   11. Поиск (> X)       12. Вывести список\n"
			<< "0. Выход\n";

		try
		{
			int cmd = readInt("Выбор: ");
			if (cmd == 0)
				break;

			switch (cmd)
			{
			case 1:
				list.push_front(readInt("Значение: "));
				if (list.size() == 1) it = list.begin();
				break;
			case 2:
				list.push_back(readInt("Значение: "));
				if (list.size() == 1) it = list.begin();
				break;
			case 3:
				it = list.insert(it, readInt("Значение: "));
				break;
			case 4:
				it = list.erase(it);
				break;
			case 5:
				std::cout << "*it = " << *it << '\n';
				break;
			case 6:
				*it = readInt("Новое значение: ");
				break;
			case 7:
				++it;
				std::cout << (it == list.end() ? "Достигнут end()\n" : "Сдвиг выполнен\n");
				break;
			case 8:
				--it;
				std::cout << "*it = " << *it << '\n';
				break;
			case 9:
				it = list.begin();
				break;
			case 10:
			{
				int target = readInt("Искать значение: ");
				auto found = List<int>::find_if(list.begin(), list.end(),
					[target](int x) { return x == target; });
				if (found != list.end())
				{
					it = found;
					std::cout << "Найдено: " << *it << '\n';
				}
				else
					std::cout << "Не найдено\n";
				break;
			}
			case 11:
			{
				int limit = readInt("Найти первый элемент > ");
				auto found = List<int>::find_if(list.begin(), list.end(),
					[limit](int x) { return x > limit; });
				if (found != list.end())
				{
					it = found;
					std::cout << "Найдено: " << *it << '\n';
				}
				else
					std::cout << "Не найдено\n";
				break;
			}
			case 12:
				std::cout << "Список (" << list.size() << "): " << list << '\n';
				break;
			default:
				std::cout << "Неизвестная команда\n";
			}
		}
		catch (const std::exception& e)
		{
			std::cout << "Ошибка: " << e.what() << '\n';
		}
	}
	return 0;
}