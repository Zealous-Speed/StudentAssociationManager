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

ofstream &Mystring::write(ofstream &out) const {
    out << _len << ' ' << _start;
    return out;
}

ifstream &Mystring::read(ifstream &in) {
    in >> _len;
    delete[] _start;
    _start = new char[_len + 1];
    in.get();
    in.read(_start, _len);
    _start[_len] = '\0';
    return in;
}

// Student
ofstream &Student::write(ofstream &out) const {
    out << _id << ' ';
    _name.write(out);
    out << ' ';
    _prof.write(out);
    out << ' ';
    out << _score;
    return out;
}

ifstream &Student::read(ifstream &in) {
    in >> _id;
    _name.read(in);
    _prof.read(in);
    in >> _score;
    return in;
}

// Graduate
ofstream &Graduate::write(ofstream &out) const {
    Student::write(out);
    out << ' ';
    _supervisor.write(out);
    out << ' ';
    _focus.write(out);
    return out;
}

ifstream &Graduate::read(ifstream &in) {
    Student::read(in);
    _supervisor.read(in);
    _focus.read(in);
    return in;
}

// StudentList
ofstream &StudentListEx::write(ofstream &out) const {
    int flag;
    for (auto p = _list.begin(); p < _list.end(); ++p) {
        if (dynamic_cast<Graduate *>(*p) == nullptr)
            flag = 1;
        else flag = 2;
        out << flag << ' ';
        (*p)->write(out);
        out << '\n';
    }
    out << -1;
    return out;
}

ifstream &StudentListEx::read(ifstream &in) {
    Student *s0;
    int flag;
    while (in >> flag && flag != -1) {
        if (flag == 1) s0 = new Student;
        else s0 = new Graduate;
        s0->read(in);
        add_student(s0);
    }
    return in;
}