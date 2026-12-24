#include "Association.h"
#include <iostream>
#include <iomanip>
#define DELTA 10

Student *Association::operator [](int i) {
    if (i < 0 || i >= _len)
        exit(1);
    return _list[i];
}

const Student *Association::operator [](int i) const {
    if (i < 0 || i >= _len)
        exit(1);
    return _list[i];
}

int Association::add_student(Student *s) {
    for (int i = 0; i < _len; i++)
        if (_list[i] == s)
            return 0;
    if (_len >= _size) {
        Student **p = new Student *[_size + DELTA];
        if (p == nullptr)
            return 0;
        for (int i = 0; i < _len; i++)
            p[i] = _list[i];
        delete[] _list;
        _list = p;
        _size += DELTA;
    }
    _list[_len] = s;
    _list[_len]->increase_ref();
    _len++;
    return 1;
}

int Association::delete_student(int id) {
    if (_len <= 0)
        return -1;
    for (int i = 0; i < _len; i++)
        if (_list[i]->get_id() == id) {
            _list[i]->decrease_ref();
            for (int j = i; j < _len - 1; j++)
                _list[j] = _list[j + 1];
            --_len;
            return i + 1;
        }
    return 0;
}

int Association::clear() {
    for (int i = 0; i < _len; i++) {
        _list[i]->decrease_ref();
    }
    delete[] _list;
    _list = nullptr;
    _len = 0;
    _size = 0;
    return 1;
}
