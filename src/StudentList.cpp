#include "StudentList.h"

#include <algorithm>
#include <iostream>
#include <iomanip>
#define DELTA 10
using namespace std;

StudentList &StudentList::operator=(StudentList &&s) noexcept {
    if (&s != this)
        swap(_list, s._list);
    return *this;
}

int StudentList::add_student(Student *s) {
    _list.push_back(s);
    return 1;
}

int StudentList::delete_student(int num) {
    if (_list.size() == 0)
        return 0;
    auto i = find_if(
            _list.begin(),
            _list.end(),
            [num](Student *s) {
                return s->get_id() == num;
            }
        );
    if (i == _list.end())
        return -1;
    else if ((*i)->get_ref())
        return -2;
    else {
        delete *i;
        _list.erase(i);
        return 1;
    }
}

int StudentList::clear() {
    for (const auto &x:_list)
        if (x->get_ref())
            return 0;
    for (auto &x:_list)
        delete x;
    _list.clear();
    return 1;
}

Student *StudentList::locate_student(int id) {
    for (auto i = _list.begin(); i < _list.end(); ++i)
        if ((*i)->get_id() == id)
            return *i;
    return nullptr;
}

const Student *StudentList::locate_student(int id) const {
    for (auto i = _list.begin(); i < _list.end(); ++i)
        if ((*i)->get_id() == id)
            return *i;
    return nullptr;
}