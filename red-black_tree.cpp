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
    bool color; // false = black true = red
    Tree_node<T>* parent;
    Tree_node<T>* left_child;
    Tree_node<T>* right_child;
    Tree_node<T>() {
        parent = nullptr;
        left_child = nullptr; 
        right_child = nullptr;
        color = 0;
    }
    Tree_node<T>(T _data, int _idx) {
        data = _data;
        parent = nullptr;
        left_child = nullptr;
        right_child = nullptr;
        idx = _idx;
        color = 1; 
    }
    ~Tree_node<T>() {
        parent = nullptr;
        left_child = nullptr;
        right_child = nullptr;
    }
    std::string get_color() {
        if (color == 0)
            return "Black";
        return "Red";
    }
};
template<typename T>
class Tree {
public:
    unsigned int size;
    Tree_node<T>* root;
    Tree_node<T>* nil;
    Tree() {
        size = 0;
        root = nullptr;
        nil = new Tree_node<T>();
        nil->left_child = nil;
        nil->right_child = nil;
    }
    ~Tree() {
        //clear();
    }
    void add(T data, int (*compare)(T, T)) {
        Tree_node<T>* a = new Tree_node<T>(data, size);
        Tree_node<T>* tmp = root;
        unsigned int i = 0;
        if (size == 0)
        {
            root = a;
            root->color = 0;
            a->left_child = nil;
            a->right_child = nil;   
            size++;
            return;
        }
        else {
            while (i < size) {
                i++;
                if (compare(a->data, tmp->data) == 0) return;
                if (compare(a->data, tmp->data) < 0) {
                    if (tmp->left_child == nil)
                    {
                        tmp->left_child = a;
                        a->parent = tmp;
                        a->left_child = nil;
                        a->right_child = nil;
                        tmp = tmp->left_child;
                        break;
                    }
                    tmp = tmp->left_child;
                }
                else {
                    if (tmp->right_child == nil)
                    {
                        tmp->right_child = a;
                        a->parent = tmp;
                        a->left_child = nil;
                        a->right_child = nil;
                        tmp = tmp->right_child;
                        break;
                    }
                    tmp = tmp->right_child;
                }
            }
        }
        size++;
        while (a != root and a->parent->color == 1) {
            if (a->parent == a->parent->parent->left_child) {
                Tree_node<T>* uncle = a->parent->parent->right_child;
                if (uncle->color == 1)
                {
                    a->parent->color = 0;
                    uncle->color = 0;
                    a->parent->parent->color = 1;
                    a = a->parent->parent;
                }
                else {
                    if (a == a->parent->right_child) {
                        a = a->parent;
                        left_rotation(a);
                    }
                    a->parent->color = 0;
                    a->parent->parent->color = 1;
                    right_rotation(a->parent->parent);
                }
            }
            else {
                Tree_node<T>* uncle = a->parent->parent->left_child;
                if (uncle->color == 1) {
                    a->parent->color = 0;
                    uncle->color = 0;
                    a->parent->parent->color = 1;
                    a = a->parent->parent;
                }
                else {
                    if (a == a->parent->left_child)
                    {
                        a = a->parent;
                        right_rotation(a);
                    }
                    a->parent->color = 0;
                    a->parent->parent->color = 1;
                    left_rotation(a->parent->parent);
                }
            }
        }
        
        root->color = 0;
    }
    Tree_node<T>* find(T data, int(*compare)(T, T))
    {
        Tree_node<T>* tmp = root;
        while (tmp != nil) {
            if (compare(data, tmp->data) == 0) return tmp;
            if (compare(data, tmp->data) < 0) tmp = tmp->left_child;
            else tmp = tmp->right_child;
        }
        return nullptr;
    }
    void pre_order(Tree_node<T>* a, List<Tree_node<T>*>* ll)
    {
        if (a != nil and a != nullptr)
        {
            ll->add_last(a);
            pre_order(a->left_child, ll);
            pre_order(a->right_child, ll);
        }
    }
    void in_order(Tree_node<T>* a, List<Tree_node<T>*>* ll)
    {
        if (a != nil)
        {
            in_order(a->left_child, ll);
            ll->add_last(a);
            in_order(a->right_child, ll);
        }
    }
    std::string to_str(std::string(*to_string)(T))
    {
        std::string a = "rozmiar drzewa: " + std::to_string(size) + "\n";
        a += "wysokosc drzewa: " + std::to_string(height()) + "\n";
        List<Tree_node<T>*> l;
        pre_order(root, &l);
        list_node<Tree_node<T>*>* tmp = l.first;
        if (size == 0) return a;
        if (size < 11)
        {
            if (tmp->data->left_child == nil)
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: NULL,l: NULL";
            else
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: NULL,l: " + std::to_string(tmp->data->left_child->idx);
            if (tmp->data->right_child == nil)
                a += ", r: NULL]";
            else
                a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
            a += " data: " + to_string(tmp->data->data) + "\n";
            for (int i = 1; i < l.size; i++)
            {
                tmp = tmp->next;
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + "[p:" + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nil)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nil)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";

            }
        }
        else {
            if (tmp->data->left_child == nil)
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: NULL,l: NULL";
            else
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: NULL,l: " + std::to_string(tmp->data->left_child->idx);
            if (tmp->data->right_child == nil)
                a += ", r: NULL]";
            else
                a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
            a += " data: " + to_string(tmp->data->data) + "\n";
            for (int i = 1; i < 6; i++)
            {
                tmp = tmp->next;
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: " + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nil)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nil)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";
            }
            tmp = l.last;
            for (int i = 1; i < 6; i++)
            {
                tmp = tmp->prev;
                a += std::to_string(tmp->data->idx) + " c: " + tmp->data->get_color() + " [p: " + std::to_string(tmp->data->parent->idx);
                if (tmp->data->left_child == nil)
                    a += " l: NULL";
                else
                    a += " l: " + std::to_string(tmp->data->left_child->idx);
                if (tmp->data->right_child == nil)
                    a += ", r: NULL]";
                else
                    a += ", r: " + std::to_string(tmp->data->right_child->idx) + "]";
                a += " data: " + to_string(tmp->data->data) + "\n";
            }
        }

        return a;
    }
    int height() {
        return get_height(root) - 1;
    }
    void clear()
    {
        List<Tree_node<T>*> l;
        in_order(root, &l);
        list_node<Tree_node<T>*>* node = l.first;
        for (int i = 0; i < l.size - 1; i++)
        {
            delete (node->data);
            node = node->next;
        }
        delete node->data;
        root = nullptr;
        size = 0;
    }
private:
    
    int get_height(Tree_node<T>* a) {

        if (a == nil or a == nullptr) return 0;
        int lh = get_height(a->left_child);
        int rh = get_height(a->right_child);
        return std::max(lh, rh) + 1;
    }
    void left_rotation(Tree_node<T>* parent)
    {
        Tree_node<T>* child = parent->right_child;
        parent->right_child = child->left_child;
        if (child->left_child != nil)
            child->left_child->parent = parent;
        child->parent = parent->parent;
        if (child->parent == nullptr)
            root = child;
        else if (parent->parent->left_child == parent)
            parent->parent->left_child = child;
        else
            parent->parent->right_child = child;
        parent->parent = child;
        child->left_child = parent;
    }
    void right_rotation(Tree_node<T>* parent)
    {
        Tree_node<T>* child = parent->left_child;
        parent->left_child = child->right_child;
        if (child->right_child != nil)
            child->right_child->parent = parent;
        child->parent = parent->parent;
        if (child->parent == nullptr)
            root = child;
        else if (parent->parent->left_child == parent)
            parent->parent->left_child = child;
        else
            parent->parent->right_child = child;
        parent->parent = child;
        child->right_child = parent;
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
int compare(int a, int b) {
    return a - b;
}
int main()
{

    Tree<int>* tr = new Tree<int>();
    int a[10];
    srand(time(0));
    for (int i = 0; i < 10; i++)
    {
        a[i] = rand() % 50;
        std::cout << a[i]<<"\n";
        tr->add(a[i], compare);
        std::cout << tr->to_str(std::to_string);
    }

    delete tr;
}

