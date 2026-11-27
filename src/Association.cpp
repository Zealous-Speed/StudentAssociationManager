#include "Association.h"
#include <iostream>
#include <iomanip>
#define DELTA 10

Student &Association::operator [](const int i) {
    if (i < 0 || i >= _len)
        exit(1);
    return const_cast<Student &>(_list[i]->get_stu());
}

const Student &Association::operator [](const int i) const {
    if (i < 0 || i >= _len)
        exit(1);
    return _list[i]->get_stu();
}

int Association::add_student(Node *s) {
    for (int i = 0; i < _len; i++)
        if (_list[i] == s)
            return 0;
    if (_len >= _size) {
        Node **p = new Node *[_size + DELTA];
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
    else {
        for (int i = 0; i < _len; i++)
            if (_list[i]->get_stu().get_id() == id) {
                _list[i]->decrease_ref();
                for (int j = i; j < _len - 1; j++)
                    _list[j] = _list[j + 1];
                --_len;
                return i + 1;
            }
        return 0;
    }
}

void Association::show() {
    std::cout << _name.get_string() << "成员\n";
    std::cout << std::setw(10) << "学号" << std::setw(10) << "姓名"
            << std::setw(10) << "专业" << std::setw(10) << "分数" << '\n';
    for (int i = 0; i < _len; i++)
        std::cout << std::setw(10) << _list[i]->get_stu().get_id()
                << std::setw(10) << _list[i]->get_stu().get_name().get_string()
                << std::setw(10) << _list[i]->get_stu().get_prof().get_string()
                << std::setw(10) << _list[i]->get_stu().get_score()
                << std::setw(10) << _list[i]->get_ref() << "\n";
}

void Association::Sort(const cmp &c) {
    for (int i = 0; i < _len; i++)
        for (int j = i + 1; j < _len; j++)
            if (c((*this)[j], (*this)[i]))
                std::swap(_list[i], _list[j]);
}

void Association::Sort(CMP c) {
    for (int i = 0; i < _len; i++)
        for (int j = i + 1; j < _len; j++)
            if (c((*this)[j], (*this)[i]))
                std::swap(_list[i], _list[j]);
}
