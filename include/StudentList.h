#ifndef _STUDENTLIST
#define _STUDENTLIST
#include "Student.h"
#include <fstream>

class StudentList {
public :
    // 默认构造函数：初始化
    StudentList() : _len(0), _head() {
    }

    StudentList(const StudentList &s) = delete;

    StudentList(StudentList &&s) noexcept
        : _len(s._len), _head() {
        _head.set_next(const_cast<Node *>(s._head.get_next()));
        s._len = 0;
        s._head.set_next(nullptr);
    }

    ~StudentList() {
        Node *p = const_cast<Node *>(_head.get_next());
        while (p) {
            _head.set_next(const_cast<Node *>(p->get_next()));
            delete p;
            p = const_cast<Node *>(_head.get_next());
        }
    }

    StudentList &operator =(const StudentList &s) = delete;

    StudentList &operator =(StudentList &&s) noexcept = delete;

    Node *operator [](const int i);

    const Node *operator [](const int i) const;

    friend std::ofstream & operator <<(std::ofstream &out, const StudentList &s);

    friend std::ifstream & operator >>(std::ifstream &in, StudentList &s);

    int add_student(Student &s);
    int delete_student(int num);
    void show();

    std::ofstream & write_b(std::ofstream &out) const;
    std::ifstream & read_b(std::ifstream &in);

    Node *get_student(int i);
    const Node *get_student(int i) const;
    int get_len() { return _len; }

private :
    Node _head;
    int _len;
};

#endif
