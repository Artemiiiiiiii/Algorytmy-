#include <iostream>
#include <string>
#include <time.h>
#include <ctime>
#include <type_traits>
template <typename T>
class Array {
protected:
	T* array;
	unsigned int size;
	unsigned int capacity;
public:
	Array() {
		size = 0;
		capacity = 1;
		array = new T[capacity];
	}
	virtual ~Array() {
		clear();
	}
	void creat() {
		capacity = capacity * 2;
		T* _array;
		_array = new T[capacity];
		for (int i = 0; i < size; i++)
		{
			_array[i] = array[i];
		}
		delete array;
		array = _array;
	}
	void add(T data)
	{
		if (size == capacity)
			creat();
		array[size] = data;
		size++;
	}
	T return_i(unsigned int i)
	{
		try {
			if (i < size)
			{
				return array[i];
			}
			throw("idneks poza tablica");
		}
		catch (unsigned int i) {}
	}
	T operator[](unsigned int i)
	{
		return return_i(i);
	}
	void replace(unsigned int i, T data) {
		if (i < size)
		{
			if constexpr (std::is_pointer_v<T>)
				delete array[i];
			array[i] = data;
		}
		try {
			if (i < size)
			{
				if constexpr (std::is_pointer_v<T>)
					delete array[i];
				array[i] = data;
			}
			else {
				throw("idneks poza tablica");
			}

		}
		catch (unsigned int i) {};

	}
	void bubble_sort(bool(*is_greater)(T, T))
	{
		if (size < 2) return;
		T tmp;
		bool is_sorted = false;
		int i = 1;
		while (!is_sorted and i < size - 1)
		{
			is_sorted = true;
			for (int j = 0; j < size - i; j++)
			{
				if (is_greater(array[j], array[j + 1]))
				{
					tmp = array[j + 1];
					array[j + 1] = array[j];
					array[j] = tmp;
					is_sorted = false;
				}
			}
			if (is_sorted) return;
			i++;
		}
	}
	void clear()
	{
		if (size == 0) return;
		if constexpr (std::is_pointer_v<T>)
		{
			for (int i = 0; i < size; i++)
			{
				delete array[i];
			}
		}
		delete array;
		capacity = 1;
		array = new T[capacity];
		size = 0;
	}
	std::string to_str(std::string(*to_string)(T)) {
		std::string n = "size = " + std::to_string(size) + "\n";
		if (size == 0) return n;
		if (size < 11)
		{
			for (int i = 0; i < size; i++)
			{
				n += "indeks " + std::to_string(i) + ": " + to_string(array[i]) + "\n";
			}
		}
		else {
			for (int i = 0; i < 3; i++)
			{
				n += "indeks " + std::to_string(i) + ": " + to_string(array[i]) + "\n";
			}
			for (int i = 3; i > 0; i--)
			{
				n += "indeks " + std::to_string(size - i) + ": " + to_string(array[size - i]) + "\n";
			}
		}
		return n;
	}
};