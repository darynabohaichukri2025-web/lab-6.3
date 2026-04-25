#include "Aggay.h"

// ===== КОНСТРУКТОРИ =====

Aggay::Aggay() noexcept(false)
{
    Head = Tail = nullptr;
    count = 0;
}

Aggay::Aggay(const value_type& a, size_type n) noexcept(false)
{
    Head = Tail = nullptr;
    count = 0;

    try
    {
        for (size_type i = 0; i < n; i++)
            push_back(a);
    }
    catch (const bad_alloc&)
    {
        clear();
        throw; 
    }
}

Aggay::Aggay(iterator first, iterator last) noexcept(false)
{
    Head = Tail = nullptr;
    count = 0;

    try
    {
        for (auto it = first; it != last; ++it)
            push_back(*it);
    }
    catch (const bad_alloc&)
    {
        clear();
        throw;
    }
}

Aggay::Aggay(const Aggay& r) noexcept(false)
{
    Head = Tail = nullptr;
    count = 0;

    try
    {
        for (Node* p = r.Head; p; p = p->next)
            push_back(p->item);
    }
    catch (const bad_alloc&)
    {
        clear();
        throw;
    }
}

Aggay::~Aggay()
{
    clear();
}

// ===== PUSH =====

void Aggay::push_back(const value_type& v)
{
    Node* n = new Node(v);

    if (!Head)
    {
        Head = Tail = n;
    }
    else
    {
        Tail->next = n;
        n->prev = Tail;
        Tail = n;
    }
    count++;
}

void Aggay::push_front(const value_type& v)
{
    Node* n = new Node(v);

    if (!Head)
    {
        Head = Tail = n;
    }
    else
    {
        n->next = Head;
        Head->prev = n;
        Head = n;
    }
    count++;
}

// ===== POP =====

Aggay::value_type Aggay::pop_front()
{
    if (!Head) throw runtime_error("empty");

    Node* t = Head;
    value_type v = t->item;

    Head = Head->next;
    if (Head) Head->prev = nullptr;
    else Tail = nullptr;

    delete t;
    count--;

    return v;
}

Aggay::value_type Aggay::pop_back()
{
    if (!Tail) throw runtime_error("empty");

    Node* t = Tail;
    value_type v = t->item;

    Tail = Tail->prev;
    if (Tail) Tail->next = nullptr;
    else Head = nullptr;

    delete t;
    count--;

    return v;
}

// ===== FRONT/BACK =====

Aggay::value_type& Aggay::front()
{
    if (!Head) throw runtime_error("empty");
    return Head->item;
}

Aggay::value_type& Aggay::back()
{
    if (!Tail) throw runtime_error("empty");
    return Tail->item;
}

// ===== FIND =====

Aggay::iterator Aggay::find(const value_type& a)
{
    for (Node* p = Head; p; p = p->next)
        if (p->item == a)
            return iterator(p);

    return end();
}

// ===== CLEAR =====

void Aggay::clear()
{
    while (Head)
    {
        Node* t = Head;
        Head = Head->next;
        delete t;
    }
    Tail = nullptr;
    count = 0;
}

// ===== SWAP =====

void Aggay::swap(Aggay& r)
{
    std::swap(Head, r.Head);
    std::swap(Tail, r.Tail);
    std::swap(count, r.count);
}

// ===== REMOVE =====

void Aggay::remove(const value_type& v)
{
    Node* p = Head;

    while (p)
    {
        if (p->item == v)
        {
            Node* del = p;

            if (p->prev) p->prev->next = p->next;
            else Head = p->next;

            if (p->next) p->next->prev = p->prev;
            else Tail = p->prev;

            p = p->next;
            delete del;
            count--;
        }
        else p = p->next;
    }
}

// ===== OPERATOR= =====

Aggay& Aggay::operator=(const Aggay& r)
{
    if (this != &r)
    {
        clear();
        for (Node* p = r.Head; p; p = p->next)
            push_back(p->item);
    }
    return *this;
}

void Aggay::splice(Aggay& A)
{
    if (A.Head == nullptr) return;

    if (Head == nullptr)
    {
        Head = A.Head;
        Tail = A.Tail;
    }
    else
    {
        Tail->next = A.Head;
        A.Head->prev = Tail;
        Tail = A.Tail;
    }

    count += A.count;

    A.Head = A.Tail = nullptr;
    A.count = 0;
}

void Aggay::merge(Aggay& A)
{
    Aggay result;

    auto it1 = begin();
    auto it2 = A.begin();

    while (it1 != end() && it2 != A.end())
    {
        if (*it1 <= *it2)
        {
            result.push_back(*it1);
            ++it1;
        }
        else
        {
            result.push_back(*it2);
            ++it2;
        }
    }

    while (it1 != end())
    {
        result.push_back(*it1);
        ++it1;
    }

    while (it2 != A.end())
    {
        result.push_back(*it2);
        ++it2;
    }

    *this = result;
    A.clear();
}

void Aggay::sort()
{
    if (empty()) return;

    for (auto i = begin(); i != end(); ++i)
    {
        for (auto j = begin(); j != end(); ++j)
        {
            if (*i < *j)
            {
                value_type tmp = *i;
                *i = *j;
                *j = tmp;
            }
        }
    }
}


Aggay operator+(const Aggay& a, const Aggay& b)
{
    if (a.count != b.count)
        throw runtime_error("Size mismatch");

    Aggay res;

    auto it1 = a.begin();
    auto it2 = b.begin();

    while (it1 != a.end())
    {
        res.push_back(*it1 + *it2);
        ++it1;
        ++it2;
    }

    return res;
}

Aggay operator-(const Aggay& a, const Aggay& b)
{
    if (a.count != b.count)
        throw runtime_error("Size mismatch");

    Aggay res;

    auto it1 = a.begin();
    auto it2 = b.begin();

    while (it1 != a.end())
    {
        res.push_back(*it1 - *it2);
        ++it1;
        ++it2;
    }

    return res;
}

Aggay operator*(const Aggay& a, const Aggay& b)
{
    if (a.count != b.count)
        throw runtime_error("Size mismatch");

    Aggay res;

    auto it1 = a.begin();
    auto it2 = b.begin();

    while (it1 != a.end())
    {
        res.push_back(*it1 * *it2);
        ++it1;
        ++it2;
    }

    return res;
}

Aggay operator/(const Aggay& a, const Aggay& b)
{
    if (a.count != b.count)
        throw runtime_error("Size mismatch");

    Aggay res;

    auto it1 = a.begin();
    auto it2 = b.begin();

    while (it1 != a.end())
    {
        if (*it2 == 0)
            throw runtime_error("Division by zero");

        res.push_back(*it1 / *it2);
        ++it1;
        ++it2;
    }

    return res;
}

Aggay& Aggay::operator+=(const Aggay& r)
{
    if (count != r.count)
        throw runtime_error("Size mismatch");

    auto it1 = begin();
    auto it2 = r.begin();

    while (it1 != end())
    {
        *it1 += *it2;
        ++it1;
        ++it2;
    }

    return *this;
}

Aggay& Aggay::operator-=(const Aggay& r)
{
    if (count != r.count)
        throw runtime_error("Size mismatch");

    auto it1 = begin();
    auto it2 = r.begin();

    while (it1 != end())
    {
        *it1 -= *it2;
        ++it1;
        ++it2;
    }

    return *this;
}

Aggay& Aggay::operator*=(const Aggay& r)
{
    if (count != r.count)
        throw runtime_error("Size mismatch");

    auto it1 = begin();
    auto it2 = r.begin();

    while (it1 != end())
    {
        *it1 *= *it2;
        ++it1;
        ++it2;
    }

    return *this;
}

Aggay& Aggay::operator/=(const Aggay& r)
{
    if (count != r.count)
        throw runtime_error("Size mismatch");

    auto it1 = begin();
    auto it2 = r.begin();

    while (it1 != end())
    {
        if (*it2 == 0)
            throw runtime_error("Division by zero");

        *it1 /= *it2;
        ++it1;
        ++it2;
    }

    return *this;
}

bool operator==(const Aggay& a, const Aggay& b)
{
    if (a.count != b.count)
        return false;

    auto it1 = a.begin();
    auto it2 = b.begin();

    while (it1 != a.end())
    {
        if (*it1 != *it2)
            return false;

        ++it1;
        ++it2;
    }

    return true;
}

bool operator!=(const Aggay& a, const Aggay& b)
{
    return !(a == b);
}

ostream& operator<<(ostream& out, const Aggay& a)
{
    for (auto p = a.Head; p; p = p->next)
        out << p->item << " ";

    return out;
}

istream& operator>>(istream& in, Aggay& a)
{
    a.clear();

    int n;
    in >> n;

    for (int i = 0; i < n; i++)
    {
        Aggay::value_type x;
        in >> x;
        a.push_back(x);
    }

    return in;
}