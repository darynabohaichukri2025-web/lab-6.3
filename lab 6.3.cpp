#include "Aggay.h"
#include <iostream>

using namespace std;

int main()
{
    cout << "================= CONSTRUCTORS =================\n";

    Aggay a;
    for (int i = 1; i <= 5; i++)
        a.push_back(i);

    cout << "A: " << a << "\n";

    Aggay b(a);
    cout << "B (copy): " << b << "\n";

    Aggay c(a.begin(), a.end());
    cout << "C (iterator constructor): " << c << "\n";

    Aggay d(10, 3);
    cout << "D (value constructor): " << d << "\n\n";


    cout << "================= FRONT / BACK =================\n";
    cout << "front A: " << a.front() << "\n";
    cout << "back A: " << a.back() << "\n\n";


    cout << "================= PUSH / POP =================\n";
    a.push_front(100);
    a.push_back(200);
    cout << "A after push: " << a << "\n";

    cout << "pop_front: " << a.pop_front() << "\n";
    cout << "pop_back: " << a.pop_back() << "\n";
    cout << "A now: " << a << "\n\n";


    cout << "================= FIND / REMOVE =================\n";
    auto f = a.find(3);
    cout << "Find 3: " << *f << "\n";

    a.remove(3);
    cout << "A after remove 3: " << a << "\n\n";


    cout << "================= ITERATOR TEST =================\n";
    cout << "Forward: ";
    for (auto it = a.begin(); it != a.end(); ++it)
        cout << *it << " ";
    cout << "\n\n";


    cout << "================= SORT =================\n";
    Aggay s;
    s.push_back(5);
    s.push_back(1);
    s.push_back(4);
    s.push_back(2);
    s.push_back(3);

    cout << "Before sort: " << s << "\n";
    s.sort();
    cout << "After sort:  " << s << "\n\n";


    cout << "================= MERGE =================\n";
    Aggay m1;
    m1.push_back(1);
    m1.push_back(3);
    m1.push_back(5);

    Aggay m2;
    m2.push_back(2);
    m2.push_back(4);
    m2.push_back(6);

    cout << "M1: " << m1 << "\n";
    cout << "M2: " << m2 << "\n";

    m1.merge(m2);

    cout << "Merged: " << m1 << "\n";
    cout << "M2 after merge: " << m2 << "\n\n";


    cout << "================= SPLICE =================\n";
    Aggay sp1;
    sp1.push_back(10);
    sp1.push_back(20);

    Aggay sp2;
    sp2.push_back(30);
    sp2.push_back(40);

    cout << "SP1: " << sp1 << "\n";
    cout << "SP2: " << sp2 << "\n";

    sp1.splice(sp2);

    cout << "SP1 after splice: " << sp1 << "\n";
    cout << "SP2 after splice: " << sp2 << "\n\n";


    cout << "================= ARITHMETIC =================\n";

    Aggay x;
    x.push_back(10);
    x.push_back(20);
    x.push_back(30);

    Aggay y;
    y.push_back(1);
    y.push_back(2);
    y.push_back(3);

    cout << "X: " << x << "\n";
    cout << "Y: " << y << "\n";

    cout << "X + Y = " << (x + y) << "\n";
    cout << "X - Y = " << (x - y) << "\n";
    cout << "X * Y = " << (x * y) << "\n";
    cout << "X / Y = " << (x / y) << "\n\n";


    cout << "================= ARITHMETIC ASSIGN =================\n";

    Aggay z = x;
    z += y;
    cout << "Z += Y: " << z << "\n";

    z -= y;
    cout << "Z -= Y: " << z << "\n";

    z *= y;
    cout << "Z *= Y: " << z << "\n";

    z /= y;
    cout << "Z /= Y: " << z << "\n\n";


    cout << "================= COMPARISON =================\n";

    Aggay comp1 = x;
    Aggay comp2 = x;
    Aggay comp3 = y;

    cout << "comp1 == comp2: " << (comp1 == comp2) << "\n";
    cout << "comp1 != comp3: " << (comp1 != comp3) << "\n\n";


    cout << "================= CLEAR =================\n";
    comp1.clear();
    cout << "comp1 empty? " << comp1.empty() << "\n";

    cout << "\n================= END =================\n";

    return 0;
}