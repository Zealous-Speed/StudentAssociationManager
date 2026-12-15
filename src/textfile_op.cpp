#include <fstream>
#include "Mystring.h"
#include "Student.h"
#include "Graduate.h"
#include "AssociationEx.h"
#include "StudentListEx.h"
using namespace std;

// Mystring
ostream &operator <<(ostream &out, const Mystring &x) {
    out << x._start;
    return out;
}

ofstream &operator <<(ofstream &out, const Mystring &x) {
    out << x._len << ' ' << x._start;
    return out;
}

ifstream &operator >>(ifstream &in, Mystring &x) {
    in >> x._len;
    delete[] x._start;
    x._start = new char[x._len + 1];
    in.get();
    in.read(x._start, x._len);
    x._start[x._len] = '\0';
    return in;
}

// Student
ofstream &Student::write(ofstream &out) const {
    out << _id << ' ';
    out << _name << ' ';
    out << _prof << ' ';
    out << _score;
    return out;
}

ifstream &Student::read(ifstream &in) {
    in >> _id;
    in >> _name;
    in >> _prof;
    in >> _score;
    return in;
}

// Graduate
ofstream &Graduate::write(ofstream &out) const {
    Student::write(out);
    out << ' ';
    out << _supervisor << ' ';
    out << _focus;
    return out;
}

ifstream &Graduate::read(ifstream &in) {
    Student::read(in);
    in >> _supervisor;
    in >> _focus;
    return in;
}

// StudentList
ofstream &StudentListEx::write(ofstream &out) const {
    int flag;
    Node *p = const_cast<Node *>(_head.get_next());
    while (p) {
        if (dynamic_cast<Graduate *>(const_cast<Student *>(p->get_stu())) == nullptr)
            flag = 1;
        else flag = 2;
        out << flag << ' ';
        p->get_stu()->write(out);
        out << '\n';
        p = p->get_next();
    }
    out << -1;
    return out;
}

ifstream &StudentListEx::read(ifstream &in) {
    Student *s0;
    int flag;
    in >> flag;
    while (flag != -1) {
        if (flag == 1) s0 = new Student;
        else s0 = new Graduate;
        s0->read(in);
        add_student(s0);
        in >> flag;
    }
    return in;
}