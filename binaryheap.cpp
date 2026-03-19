#include <iostream>
#include <string>
#include <time.h>
#include <ctime>
#include "tablica.cpp"

template<typename T>
class BinaryHeap : public Array<T> {
public:
    BinaryHeap() : Array<T>(){ }
    void insert(T data, int(*cmp)(T, T)) {
        this->add(data);
        heap_up(this->size-1, cmp);
    }
    T poll(int(*cmp)(T, T)) {
        if (this->size == 0)
        {
            throw("pusty kopiec");
        }
        else {
        T tmp = this->array[0];
        this->array[0] = this->array[this->size-1]; 
        this->size--;
        heap_down(0, cmp);
        return tmp;}
    }
private:
    void heap_up(unsigned int idx, int(*cmp)(T, T)) {
        T tmp = this->array[idx];
        if (cmp(this->array[idx], this->array[(idx - 1) / 2]) > 0 and idx > 0) {
            this->array[idx] = this->array[(idx - 1) / 2];
            this->array[(idx - 1) / 2] = tmp;
            heap_up((idx - 1) / 2, cmp);
        }
        return;
    }
    void heap_down(unsigned int idx, int(*cmp)(T, T)) {
        T tmp = this->array[idx];
        int tidx;
        if (2 * idx + 2 < this->size)
        {
            if (cmp(this->array[2 * idx + 1], this->array[2 * idx + 2]) > 0)
                tidx = 2 * idx + 1;
            else
                tidx = 2 * idx + 2;
            if (cmp(this->array[idx], this->array[tidx]) < 0)
            {
                this->array[idx] = this->array[tidx];
                this->array[tidx] = tmp; 
                heap_down(tidx, cmp);
            }
        }
        else if (2 * idx + 2 == this->size) {
            if (cmp(this->array[idx], this->array[2 * idx + 1]) < 0)
            {
                this->array[idx] = this->array[2 * idx + 1];
                this->array[2 * idx + 1] = tmp;
            }
        }
        
        return;
    }
};
struct person {
    int a;
    char b;
};
std::string person_string(person a)
{
    return std::to_string(a.a) + " " + a.b;
}
int compare(person a, person b)
{
    if (a.a - b.a != 0) return a.a - b.a;
    return a.b - b.b;
}
int main()
{   
    person so;
    BinaryHeap<person>* BH = new BinaryHeap<person>;
    const int MAX_ORDER = 1;
    srand(time(0));
    for (int o = 1; o <= MAX_ORDER; o++) {
        const int n = pow(10, o);
        clock_t t1 = clock();
        for (int i = 0; i < n; i++) {
            so.a = rand() % 5;
            so.b = (rand() % 26) + 65;
            BH->insert(so, compare);
        }
        clock_t t2 = clock();
        std::cout << "dodawanie zajelo " << double(t2 - t1) / CLOCKS_PER_SEC << " sekund\n";
        std::cout << BH->to_str(person_string);
        t1 = clock();
        for (int i = 0; i < n; i++) {
            person polled = BH->poll(compare);
            std::cout << person_string(polled)<< "\n";
        }
        t2 = clock();
        std::cout << "pobieranie zajelo " << double(t2 - t1) / CLOCKS_PER_SEC << " sekund\n";
        std::cout << BH->to_str(person_string);
        BH->clear();
    }
    delete BH;
}

