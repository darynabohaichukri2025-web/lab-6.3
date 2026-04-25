#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

class Aggay
{
public:
    typedef double value_type;
    typedef size_t size_type;

    class iterator;

private:
    struct Node
    {
        value_type item;
        Node* next;
        Node* prev;

        Node(const value_type& a = value_type())
            : item(a), next(nullptr), prev(nullptr) {
        }
    };

    long count;
    Node* Head;
    Node* Tail;

public:

    // ===== ITERATOR (як у лістингу) =====
    class iterator
    {
        friend class Aggay;

        Node* elem;

        iterator(Node* el) : elem(el) {}

    public:
        iterator() : elem(nullptr) {}
        iterator(const iterator& it) : elem(it.elem) {}

        bool operator==(const iterator& it) const { return elem == it.elem; }
        bool operator!=(const iterator& it) const { return elem != it.elem; }

        iterator& operator++()
        {
            if (elem) elem = elem->next;
            return *this;
        }

        iterator operator++(int)
        {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator& operator--()
        {
            if (elem) elem = elem->prev;
            return *this;
        }

        iterator operator--(int)
        {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        value_type& operator*()
        {
            if (!elem) throw runtime_error("Null iterator");
            return elem->item;
        }
    };

    // ===== КОНСТРУКТОРИ =====
    Aggay() noexcept(false);
    Aggay(const value_type& a, size_type n = 1) noexcept(false);
    Aggay(iterator first, iterator last) noexcept(false);
    Aggay(const Aggay& r) noexcept(false);
    ~Aggay();

    // ===== ПРИСВОЄННЯ =====
    Aggay& operator=(const Aggay& r);

    // ===== ІТЕРАТОРИ (як у методичці!) =====
    iterator begin() { return iterator(Head); }
    iterator end() { return iterator(nullptr); }

    iterator begin() const { return iterator(Head); }
    iterator end() const { return iterator(nullptr); }

    // ===== РОЗМІРИ =====
    bool empty() const { return count == 0; }
    size_type length() const { return count; }

    // ===== ДОСТУП =====
    value_type& front();
    value_type& back();

    iterator find(const value_type& a);

    // ===== МОДИФІКАТОРИ =====
    void push_front(const value_type&);
    void push_back(const value_type&);
    value_type pop_front();
    value_type pop_back();

    void insert(iterator, const value_type&);
    void erase(iterator);

    void remove(const value_type&);
    void swap(Aggay&);
    void clear();
    void splice(Aggay& A);
    void sort();
    void merge(Aggay& A);

    // ===== АРИФМЕТИКА =====
    friend Aggay operator+(const Aggay&, const Aggay&);
    friend Aggay operator-(const Aggay&, const Aggay&);
    friend Aggay operator*(const Aggay&, const Aggay&);
    friend Aggay operator/(const Aggay&, const Aggay&);

    friend bool operator==(const Aggay&, const Aggay&);
    friend bool operator!=(const Aggay&, const Aggay&);

    Aggay& operator+=(const Aggay&);
    Aggay& operator-=(const Aggay&);
    Aggay& operator*=(const Aggay&);
    Aggay& operator/=(const Aggay&);

    // ===== I/O =====
    friend ostream& operator<<(ostream&, const Aggay&);
    friend istream& operator>>(istream&, Aggay&);
};