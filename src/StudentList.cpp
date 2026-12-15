#include "StudentList.h"
#include <iostream>
#include <iomanip>
#define DELTA 10
using namespace std;

StudentList::~StudentList() {
    Node *p = _head.get_next();
    while (p) {
        _head.set_next(p->get_next());
        delete p;
        p = _head.get_next();
    }
}

StudentList &StudentList::operator =(StudentList &&s) noexcept {
    if (this != &s) {
        std::swap(_head, s._head);
        std::swap(_len, s._len);
    }
    return *this;
}

Node *StudentList::operator [](int i) {
    if (i < 0 || i >= _len)
        exit(1);
    return get_student(i + 1);
}

const Node *StudentList::operator [](int i) const {
    if (i < 0 || i >= _len)
        exit(1);
    return get_student(i + 1);
}

int StudentList::add_student(Student *s) {
    Node *n = new Node(s);
    if (!n) return -1;
    Node *p = _head.get_next();
    if (p == nullptr)
        _head.set_next(n);
    else {
        while (p->get_next())
            p = p->get_next();
        p->set_next(n);
    }
    ++_len;
    return 1;
}

int StudentList::delete_student(int num) {
    Node *p = &_head, *q;
    if (p->get_next() == nullptr)
        return 0;
    while (p->get_next() && p->get_next()->get_stu()->get_id() != num)
        p = p->get_next();
    if (p->get_next() == nullptr)
        return -1;
    else if (p->get_next()->get_ref())
        return -2;
    else {
        q = p->get_next();
        p->set_next(q->get_next());
        delete q;
        _len--;
        return 1;
    }
}

int StudentList::clear() {
    for (Node *node = _head.get_next(); node; node = node->get_next())
        if (node->get_ref())
            return 0;

    Node *p = _head.get_next();
    while (p) {
        _head.set_next(p->get_next());
        delete p;
        p = _head.get_next();
    }
    _len = 0;
    return 1;
}

Node *StudentList::get_student(int i) {
    Node *p = &_head;
    int count = 0;
    while (p) {
        if (count == i)
            break;
        else {
            p = p->get_next();
            count++;
        }
    }
    return p;
}

const Node *StudentList::get_student(int i) const {
    Node *p = const_cast<Node *>(&_head);
    int count = 0;
    while (p) {
        if (count == i)
            break;
        else {
            p = p->get_next();
            count++;
        }
    }
    return p;
}


Node *StudentList::locate_student(int id) {
    Node *p = _head.get_next();
    while (p) {
        if (p->get_stu()->get_id() == id)
            break;
        p = p->get_next();
    }
    return p;
}

const Node *StudentList::locate_student(int id) const {
    Node *p = const_cast<Node *>(_head.get_next());
    while (p) {
        if (p->get_stu()->get_id() == id)
            break;
        p = p->get_next();
    }
    return p;
}