#ifndef _STUDENTLIST
#define _STUDENTLIST
#include "Node.h"

class StudentList {
public :
    StudentList() : _head(), _len(0) {}
    StudentList(const StudentList &s) = delete;
    StudentList(StudentList &&s) noexcept: _head(std::move(s._head)), _len(s._len) { s._len = 0; }
    virtual ~StudentList();
    StudentList &operator =(const StudentList &s) = delete;
    StudentList &operator =(StudentList &&s) noexcept;
    Node *operator [](int i);
    const Node *operator [](int i) const;

    virtual std::ofstream &write(std::ofstream &out) const = 0;
    virtual std::ifstream &read(std::ifstream &in) = 0;
    virtual std::ofstream &write_b(std::ofstream &out) const = 0;
    virtual std::ifstream &read_b(std::ifstream &in) = 0;
    virtual void show() = 0;

    int add_student(Student *s);
    int delete_student(int num);
    int clear();

    Node *get_student(int i);
    const Node *get_student(int i) const;
    Node *locate_student(int id);
    const Node *locate_student(int id) const;
    int get_len() const { return _len; }

protected:
    Node _head;
    int _len;
};

#endif
