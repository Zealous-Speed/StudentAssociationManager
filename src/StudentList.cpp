#include "StudentList.h"
#include <iostream>
#include <iomanip>
#define DELTA 10
using namespace std;

Node *StudentList::operator [](const int i) {
    if (i < 0 || i >= _len)
        exit(1);
    return get_student(i + 1);
}

const Node *StudentList::operator [](const int i) const {
    if (i < 0 || i >= _len)
        exit(1);
    return get_student(i + 1);
}

int StudentList::add_student(Student &s) {
    Node *n = new Node(s);
    Node *p = const_cast<Node *>(_head.get_next());
    if (p == nullptr)
        _head.set_next(n);
    else {
        while (p->get_next())
            p = const_cast<Node *>(p->get_next());
        p->set_next(n);
    }
    ++_len;
    return 1;
}

int StudentList::delete_student(int num) {
    Node *p = &_head, *q;
    if (p->get_next() == nullptr)
        return 0;
    else {
        while (p->get_next() && p->get_next()->get_stu().get_id() != num)
            p = const_cast<Node *>(p->get_next());
        if (p->get_next() == nullptr)
            return -1;
        else if (p->get_next()->get_ref())
            return -2;
        else {
            q = const_cast<Node *>(p->get_next());
            p->set_next(const_cast<Node *>(q->get_next()));
            delete q;
            _len--;
            return 1;
        }
    }
}

Node *StudentList::get_student(int i) {
    Node *p = &_head;
    int count = 0;
    while (p) {
        if (count == i)
            break;
        else {
            p = const_cast<Node *>(p->get_next());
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
            p = const_cast<Node *>(p->get_next());
            count++;
        }
    }
    return p;
}

void StudentList::show() {
    cout << "所有学生：\n";
    cout << setw(10) << "学号" << setw(10) << "姓名"
            << setw(10) << "专业" << setw(10) << "分数" << '\n';
    for (int i = 1; i <= _len; i++)
        cout << setw(10) << get_student(i)->get_stu().get_id()
                << setw(10) << get_student(i)->get_stu().get_name().get_string()
                << setw(10) << get_student(i)->get_stu().get_prof().get_string()
                << setw(10) << get_student(i)->get_stu().get_score()
                << setw(10) << get_student(i)->get_ref() << "\n";
}

std::ofstream & StudentList::write_b(std::ofstream &out) const {
    for (int i = 0; i < _len; i++)
        get_student(i + 1)->get_stu().write_b(out);
    return out;
}

std::ifstream & StudentList::read_b(std::ifstream &in) {
    Student s0;
    while (s0.read_b(in))
        add_student(s0);
    return in;
}