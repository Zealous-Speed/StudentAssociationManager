#include"StudentList.h"
#include<iostream>
#include<iomanip>
#define DELTA 10
using namespace std;

int StudentList::add_student(Student &s){
    Node* n = new Node(s);
    Node* p = _head.get_next();
    if (p == nullptr)
        _head.set_next(n);
    else {
        while (p->get_next())
            p = p->get_next();
        p->set_next(n);
    }
    ++ _len;
    return 1;
}

int StudentList::delete_student(int num){
    Node *p = _head.get_next(), *q;
    if (p == nullptr)
        return 0;
    else {
        if (p->get_stu().get_id() == num) {
            if (p->get_ref())
                return -2;
            else {
                delete p;
                _head.set_next(nullptr);
                _len --;
                return 1;
            }
        }
        while (p->get_next() && p->get_next()->get_stu().get_id() != num)
            p = p->get_next();
        if (p->get_next() == nullptr)
            return -1;
        else if (p->get_next()->get_ref())
            return -2;
        else {
            q = p->get_next();
            p->set_next(q->get_next());
            delete q;
            _len --;
            return 1;
        }
    }
}

Node* StudentList::get_student(int i) {
    Node *p = _head.get_next();
    int count = 1;
    while (p) {
        if (count == i)
            break;
        else {
            p = p->get_next();
            count ++;
        }
    }
    return p;
}

void StudentList::show() {
    cout << "所有学生：\n";
    cout << setw(10) << "学号" << setw(10) << "姓名"
        << setw(10) << "专业" << setw(10) << "分数" << '\n';
    for (int i = 1; i <= _len; i ++)
        cout << setw(10) << get_student(i)->get_stu().get_id() 
        << setw(10) << get_student(i)->get_stu().get_name().get_string() 
        << setw(10) << get_student(i)->get_stu().get_prof().get_string() 
        << setw(10) << get_student(i)->get_stu().get_score()
        << setw(10) << get_student(i)->get_ref() << "\n";
}