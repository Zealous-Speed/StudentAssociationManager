#include <fstream>
#include "Mystring.h"
#include "Student.h"
using namespace std;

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

ofstream &operator <<(ofstream &out, const Student &s) {
    out << s._id << ' ';
    out << s._name << ' ';
    out << s._prof << ' ';
    out << s._score << '\n';
    return out;
}

ifstream &operator >>(ifstream &in, Student &s) {
    in >> s._id;
    in >> s._name;
    in >> s._prof;
    in >> s._score;
    return in;
}
