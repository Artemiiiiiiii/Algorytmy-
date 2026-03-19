#include <iostream>
#include <string>
#include <cmath>
#include <time.h>
#include <ctime>
#include "List.cpp"
template<typename T>
class Tree_node {
public:
    T data;
    unsigned int idx;
    Tree_node<T>* parent;
    Tree_node<T>* left_child;
    Tree_node<T>* right_child;
    Tree_node<T>(T _data, int _idx) {
        data = _data;
        parent = nullptr;
        left_child = nullptr;
        right_child = nullptr;
        idx = _idx;
    }
    ~Tree_node<T>() {
        parent = nullptr;
        left_child = nullptr;
        right_child = nullptr;
    }
};
template<typename T>
class Tree {
public:
    unsigned int size;
    Tree_node<T>* root;
    Tree() {
        size = 0;
        root = nullptr;
    }
    ~Tree() {
        clear();
    }
    void add(T data, int (*compare)(T, T)) {
        Tree_node<T>* a = new Tree_node<T>(data, size);
        Tree_node<T>* tmp = root;
        unsigned int i = 0;
        if (size == 0)
            root = a;
        else {
            while (i < size) {
                i++;
                if (compare(a->data, tmp->data) <= 0) {
                    if (tmp->left_child == nullptr)
                    {
                        tmp->left_child = a;
                        a->parent = tmp;
                        break;
                    }
                    tmp = tmp->left_child;
                }
                else {
                    if (tmp->right_child == nullptr)
                    {
                        tmp->right_child = a;
                        a->parent = tmp;
                        break;
                    }
                    tmp = tmp->right_child;
                }
            }
        }
        size++;
    }
    Tree_node<T>* find(T data, int(*compare)(T, T))
    {
        Tree_node<T>* tmp = root;
        while (tmp != nullptr) {
            if (compare(data, tmp->data) == 0) return tmp;
            if (compare(data, tmp->data) < 0) tmp = tmp->left_child;
            else tmp = tmp->right_child;
        }
        return nullptr;
    }
    bool find_delete(Tree_node<T>* tmp)
    {
        if (tmp == nullptr) return false;
        size--;
        if (tmp->left_child == nullptr and tmp->right_child == nullptr)
        {
            if (tmp == root)
                root = nullptr;
            else {
                if(tmp->parent->left_child == tmp)
                    tmp->parent->left_child = nullptr;
                else
                    tmp->parent->right_child = nullptr;
            }
            delete tmp;
            tmp = nullptr;
            return true;
        }
        if (tmp->left_child == nullptr)
        {
            if (tmp == root)
            {
                root = tmp->right_child;
                root->parent = nullptr;
            }
            else {
                if (tmp->parent->left_child == tmp)
                    tmp->parent->left_child = tmp->right_child;
                else
                    tmp->parent->right_child = tmp->right_child;
                tmp->right_child->parent = tmp->parent;
            }
            
            delete tmp;
            tmp = nullptr;
            return true;
        }
        if (tmp->right_child == nullptr)
        {
            if (tmp == root)
                root = tmp->left_child;
            else {
                if (tmp->parent->left_child == tmp)
                    tmp->parent->left_child = tmp->left_child;
                else
                    tmp->parent->right_child = tmp->left_child;
            }
            tmp->left_child->parent = tmp->parent;
            delete tmp;
            tmp = nullptr;
            return true;
        }
        Tree_node<T>* a = tmp->left_child;
        while (a->right_child != nullptr) {
            a = a->right_child;
        }
        if (a->parent->left_child != a)
        { 
            a->parent->right_child = a->left_child;
            if (a->left_child != nullptr)
                a->left_child->parent = a->parent;
            if (a->left_child != nullptr)
                a->left_child->parent = a->parent;
            a->left_child = tmp->left_child;
           
            if(a->left_child != nullptr)
                a->left_child->parent = a;
        }
        else
        {
            if (a->left_child != nullptr)
                a->left_child = a->left_child;
        }
        a->right_child = tmp->right_child;
        a->right_child->parent = a;
        a->parent = tmp->parent;
        if (tmp == root) root = a;
        else if (tmp->parent->left_child == tmp) tmp->parent->left_child = a;
        else tmp->parent->right_child = a;
        delete tmp;
        tmp = nullptr;
        return true;
       
    }
    void pre_order(Tree_node<T>* a, List<Tree_node<T>*>* ll)
    {
        if (a != nullptr)
        {
            ll->add_last(a);
            pre_order(a->left_child, ll);
            pre_order(a->right_child, ll);
        }
    }
    void in_order(Tree_node<T>* a, List<Tree_node<T>*>* ll)
    {
        if (a != nullptr)
        {
            pre_order(a->left_child, ll);
            ll->add_last(a);
            pre_order(a->right_child, ll);
        }
    }
    std::string to_str(std::string(*to_string)(T))
    {
        std::string a = "rozmiar drzewa: " + std::to_string(size) + "\n";
        a += "wysokosc drzewa: " + std::to_string(height()) + "\n";
        List<Tree_node<T>*> l;
        pre_order(root, &l);
        list_node<Tree_node<T>*>* tmp=l.first;
        if (size == 0) return a;
        if (size < 11)
        {
            if (tmp->data->left_child == nullptr)
                a += std::to_string(tmp->data->idx) + " [p: NULL,l: NULL";
            else
                a += std::to_string(tmp->data->idx) + " [p: NULL,l: " + std::to_string(tmp->data->left_child->idx);
            if (tmp->data->right_child == nullptr)
                a += ", r: NULL]";
            else
                a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
            a += " data: " + to_string(tmp->data->data) + "\n";
            for (int i = 1; i < l.size; i++)
            {
                tmp = tmp->next;
                a += std::to_string(tmp->data->idx) + " [p: " + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nullptr)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nullptr)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";

            }
        }
        else {
            if (tmp->data->left_child == nullptr)
                a += std::to_string(tmp->data->idx) + " [p: NULL,l: NULL";
            else
                a += std::to_string(tmp->data->idx) + " [p: NULL,l: " + std::to_string(tmp->data->left_child->idx);
            if (tmp->data->right_child == nullptr)
                a += ", r: NULL]";
            else
                a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
            a += " data: " + to_string(tmp->data->data) + "\n";
            for (int i = 1; i < 6; i++)
            {
                tmp = tmp->next;
                a += std::to_string(tmp->data->idx) + " [p: " + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nullptr)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nullptr)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";
            }
            tmp = l.last;
            for (int i = 1; i < 6; i++)
            {
                tmp = tmp->prev;
                a += std::to_string(tmp->data->idx) + " [p: " + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nullptr)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nullptr)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";
            }
        }

        return a;
    }
    int get_height(Tree_node<T>* a) {

        if (a == nullptr) return 0;
        int lh = get_height(a->left_child);
        int rh = get_height(a->right_child);
        return std::max(lh, rh) + 1;
    }
    int height() {
        return get_height(root)-1;
    }
    void clear() {
        while (root != nullptr)
        {
            find_delete(root);
           
        }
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
std::string person_string(Tree_node<person>* a)
{
    return std::to_string(a->data.a) + " " + a->data.b;
}
int compare(person a, person b)
{
    if (a.a - b.a != 0) return a.a - b.a;
    return a.b - b.b;
}
int main()
{
    std::cout << RAND_MAX << std::endl;
    const int MAX_ORDER = 7;
    Tree<person>* tr = new Tree<person>;
    person so;
    srand(time(0));
    for (int o = 1; o <= MAX_ORDER; o++)
    {
        const int n = pow(10, o); // rozmiar danych
        // dodawanie do drzewa
        clock_t t1 = clock();
        for (int i = 0; i < n; i++)
        {
            so.a = ((rand()<<15)+rand()) % 1000001;
            so.b = (rand() % 26) + 65;
            tr->add(so, compare);
        }
        clock_t t2 = clock();
        std::cout << "dodawanie zajelo " << double(t2 - t1) / CLOCKS_PER_SEC << " sekund\n";
        std::cout << "h/log2(n+1) = " << double(tr->height()) / log2(n+1)<<"\n";
        std::cout << tr->to_str(person_string);
        const int m = pow(10, 4);
        int hits = 0;
        t1 = clock();
        for (int i = 0; i < m; i++)
        {
            so.a = rand() % 10001;
            so.b = (rand() % 26) + 65;
            if (tr->find_delete(tr->find(so, compare)))
                hits++;
            
        }
        t2 = clock();
        std::cout << "wyszukiwanie zajelo " << double(t2 - t1) / CLOCKS_PER_SEC << " sekund\n";
        std::cout << "liczba trafien: " << hits << "\n";
        tr->clear();
    }
    delete tr;
    return 0;
}

