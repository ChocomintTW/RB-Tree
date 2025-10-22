#include "rbtree.h"

#include <iostream>
using namespace std;

RBTree rbt;

void insert_test() {
    rbt.insert(60);
    rbt.insert(15);
    rbt.insert(9);
    rbt.insert(85);
    rbt.insert(95);
    rbt.insert(99);
    rbt.insert(7);
    rbt.insert(6);
    rbt.insert(8);
    rbt.insert(90);
    rbt.insert(80);
    rbt.insert(45);
    rbt.insert(66);
    rbt.insert(70);
    rbt.insert(75);
    rbt.insert(55);
    rbt.insert(50);

    rbt.print(true);
}

void search_test() {
    cout << rbt.search(80) << "\n";
    cout << rbt.search(95) << "\n";
    cout << rbt.search(20) << "\n";  // NULL
    cout << rbt.search(34) << "\n";  // NULL
}

void delete_test() {
    rbt.rb_delete(8);
    rbt.rb_delete(6);
    rbt.print(true);
    rbt.rb_delete(50);
    rbt.rb_delete(85);
    rbt.print(true);
    rbt.rb_delete(9);
    rbt.rb_delete(7);
    rbt.print(true);
}

int main() {
    insert_test();
    search_test();
    delete_test();

    return 0;
}