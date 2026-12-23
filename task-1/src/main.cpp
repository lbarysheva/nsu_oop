#include <iostream>
#include "BitArray.h"

void show(const char* name, const BitArray& a)
{
    std::cout << name << ": ";
    for (int i = a.size() - 1; i >= 0; --i) {
        std::cout << a[i];
    }
    std::cout << std::endl;
}

int main(){
    BitArray a(8, 5);
    BitArray b(8, 3);
    // show("a", a);
    // BitArray c = a;
    ~a;

    // a.set(7);
    // show("a.set(7)", a);
    // a.reset(0);
    // show("a.reset(0)", a);
    // std::cout << "a[7] = " << a[7] << ", count = " << a.count() << std::endl;
    //
    // a.push_back(true);
    // show("push_back(1)", a);
    // a.resize(12, true);
    // show("resize(12, 1)", a);
    // a.clear();
    // std::cout << "empty after clear: " << a.empty() << std::endl;

    return 0;
}

