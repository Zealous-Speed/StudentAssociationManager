#ifndef STULIST_NODE_H
#define STULIST_NODE_H
#include "Student.h"
#include "Graduate.h"

class Node {
public :
    Node(): _ref(0), _s(nullptr), _next(nullptr) {}
    Node(const Student *s) : _ref(0), _s(const_cast<Student *>(s)), _next(nullptr) {}
    Node(const Node &n) = delete;
    Node(Node &&n) noexcept: _ref(n._ref), _s(n._s), _next(n._next) {
        n._ref = 0;
        n._s = nullptr;
        n._next = nullptr;
    }
    Node &operator =(const Node &n) = delete;
    Node &operator =(Node &&n) noexcept {
        if (&n != this) {
            delete _s;
            delete _next;
            _ref = n._ref;
            _s = n._s;
            _next = n._next;
            n._ref = 0;
            n._s = nullptr;
            n._next = nullptr;
        }
        return *this;
    }
    ~Node() { delete _s; }

    int get_ref() const { return _ref; }
    const Student *get_stu() const { return _s; }
    Node *get_next() { return _next; }
    const Node *get_next() const { return _next; }

    int increase_ref() { return ++_ref; }
    int decrease_ref() { return --_ref; }
    void set_next(Node *p) { _next = p; }
    Student *set_stu(Student *stu) {
        Student *old = _s;
        _s = stu;
        return old;
    }

private :
    int _ref;
    Student *_s;
    Node *_next;
};

#endif //STULIST_NODE_H
