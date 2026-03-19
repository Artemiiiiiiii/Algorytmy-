#include <iostream>
#include <cstdlib>
#include <string>
#include <time.h>
#include <ctime>
using namespace std;
template <class T>
struct list_node
{
	T data;
	list_node<T>* next;
	list_node<T>* prev;
	list_node<T>(T a)
	{
		next = nullptr;
		prev = nullptr;
		data = a;
	}
	
};
template <class T>
class List {
public:
	list_node<T>* first;
	list_node<T>* last;
	unsigned int size;
	List() {
		last = nullptr;
		first = nullptr;
		size = 0;
	}
	~List() {
		clear();
	}
	void add_first(T date)
	{
		list_node<T>* node = new list_node<T>(date);
		if (size == 0)
		{
			first = node;
			last = node;
		}
		else
		{
			first->prev = node;
			node->next = first;
			first = node;
		}
		size++;
	}
	void add_last(T date)
	{
		list_node<T>* node = new list_node<T>(date);
		if (size == 0)
		{
			first = node;
			last = node;
		}
		else
		{
			last->next = node;
			node->prev = last;
			last = node;
		}
		size++;
	}
	void delete_last()
	{
		if (size != 0)
		{
			if (size == 1)
			{
				delete first;
				first = nullptr;
				last = nullptr;
			}
			else
			{
				last = last->prev;
				delete last->next;
				last->next = nullptr;
			}
			size--;
		}
	}
	void delete_first()
	{
		if (size != 0)
		{
			if (size == 1)
			{
				delete last;
				first = nullptr;
				last = nullptr;
			}
			else
			{
				first = first->next;
				delete first->prev;
				first->prev = nullptr;
			}
			size--;
		}
	}
	T return_i(unsigned int idx)
	{
		list_node<T>* node = nullptr;
		if (size < idx or size == 0)
		{
			exit(-1);
		}
		else
		{
			if (idx > size / 2)
			{
				node = last;
				for (int i = size - 1; i > idx; i--)
				{
					node = node->prev;
				}
			}
			else
			{
				node = first;
				for (int i = 0; i < idx; i++)
				{
					node = node->next;
				}
			}
		}
		return node->data;
	}
	void replace(unsigned int idx, T data)
	{
		list_node<T>* a = new list_node<T>(data);
		list_node<T>* node = nullptr;
		if (size < idx )
		{
			exit(0);
		}
		else if ( size == 1)
		{
			delete first;
			first = a;
			last = a;
		}
		else if (idx == 0)
		{
			node = first->next;
			delete first;
			first = a;
			node->prev = a;
			a->next = node;
			a->prev = nullptr;
		}
		else if (idx == size - 1)
		{
			node = last->prev;
			delete last;
			a->prev = node;
			node->next = a;
			last = a;
		}
		else
		{
			if (idx > size / 2)
			{
				node = last;
				for (int i = size - 1; i > idx; i--)
				{
					node = node->prev;
				}
			}
			else
			{
				node = first;
				for (int i = 0; i < idx; i++)
				{
					node = node->next;
				}
			}
			a->next = node->next;
			node->prev->next = a;
			delete a->next->prev;
			a->next->prev = a;
		}
	}
	T* find(T data, bool (*compare)(T, T))
	{
		list_node<T>* node = first;
		for (int i = 0; i < size; i++) {
			if (compare(data, node->data)) {
				return &node->data;
			}
			node = node->next;
		}
		return nullptr;
	}
	bool find_delete(T data, bool (*compare)(T, T))
	{
		list_node<T>* node = nullptr;
		list_node<T>* a = first;
		for (int i = 0; i < size; i++) {
			if (compare(data, a->data)) {
				node = a;
				break;
			}
			a = a->next;
		}
		if (node == nullptr)
			return false;
		if (size == 1) {
			delete first;
			first = nullptr;
			last = nullptr;
			size--;
			return true;
		}
		if (a == first)
		{
			node = a->next;
			node->prev = nullptr;
			delete a;
			first = node;
			size--;
			return true;
		}
		if (a == last)
		{
			node = a->prev;
			delete a;
			node->next = nullptr;
			last = node;
			size--;
			return true;
		}
		node = a->prev;
		a->next->prev = node;
		node->next = a->next;
		delete a;
		size--;
		return true;

	}
	void add_ordered(T data, bool(*cmp)(T, T))
	{
		list_node<T>* node = new list_node<T>(data);
		list_node<T>* a = first;
		unsigned int i = 0;
		if (size == 0) {
			first = node;
			last = node;
			size++;
		}
		else {
			while (cmp(data, a->data) and i < size - 1) {
				a = a->next;
				i++;
			}
			if (i == size - 1 and cmp(data,a->data)) {
				add_last(data);
			}
			else {
				if (i == 0)
				{
					add_first(data);
				}
				else {
					a->prev->next = node;
					node->next = a;
					node->prev = a->prev;
					a->prev = node;
					size++;
				}
				
			}
		}
		
	}
	void clear()
	{
		list_node<T>* node = first;
		if (size == 0) return;
		for (int i = 0; i < size-1; i++)
		{
			node = node->next;
			delete node->prev;
		}
		delete last;
		first = nullptr;
		last = nullptr;
		size = 0;
	}
	string tostr(string (*to_string)(T))
	{
		string a = "rozmiar listy " + std::to_string(size)+"\n";
		list_node<T>* node=first;
		if (size == 0)
			return a;
		else if (size < 6)
		{
			for (int i = 0; i < size; i++)
			{
				a = a + "element " + std::to_string(i) + " " + to_string(node->data) + "\n";
				node = node->next;
			}
		}
		else
		{
			for (int i = 0; i < 3; i++)
			{
				a = a +"element "+std::to_string(i)+" " + to_string(node->data) + "\n";
				node = node->next;
			}
			node = last->prev->prev;
			for (int i = 3; i > 1; i--)
			{
				a = a + "element " + std::to_string(size-i) + " " + to_string(node->data) + "\n";
				node = node->next;
			}
			a += "ostatni element " + std::to_string(size - 1) + " " + to_string(node->data) + "\n";

		}
		return a;
	}
	T operator[](unsigned int i)
	{
		return return_i(i);
	}
};
struct person {
	int a;
	char b;
};
string person_string(person a)
{
	return to_string(a.a) + " " + a.b;
}
bool compare_person(person c, person b)
{
	if (c.a == b.a and c.b==b.b)
		return true;
	return false;

}
bool cmp_person(person a, person b)
{
	if (a.a > b.a)
		return true;
	else if(a.a<b.a)
		return false;
	else {
		if (a.b > b.b)
			return true;
		return false;
	}
}

int main()
{
	const int MAX_ORDER = 1;
	List<person>* ll = new List<person>();
	srand(time(0));
	person so;
	for (int o = 1; o <= MAX_ORDER; o++)
	{
		const int n = pow(10, o);
		//dodawanie do listy
		clock_t t1 = clock();
		for (int i = 0; i < n; i++)
		{
			so.a = rand() % 10001;
			so.b = (rand() % 26) + 65;
			//ll->add_first(so);
			ll->add_ordered(so, cmp_person);
		}
		clock_t t2 = clock();
		double time1 = t2 - t1;
		std::cout << "czas dodawania: " << double(time1) / CLOCKS_PER_SEC << "sekund" << endl;
		std::cout << ll->tostr(person_string);
		const int m = pow(10, 4);
		t1 = clock();
		for (int i = 0; i < m; i++)
		{
			so.a = rand() % 10001;
			so.b = (rand() % 26) + 65;
			ll->find_delete(so, compare_person);
		}
		t2 = clock();
		time1 = t2 - t1;
		std::cout << "czas usuwania: " << double(time1)/CLOCKS_PER_SEC << "sekund" << endl;
		std::cout << ll->tostr(person_string);
		ll->clear();
	}
	delete ll;
	return 0;
	

}
