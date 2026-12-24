#ifndef _STUDENTLIST
#define _STUDENTLIST
#include <algorithm>
#include <vector>

#include "Student.h"
#include "Graduate.h"

struct cmp {
    bool operator() (const Student *a, const Student *b) const;
};

class StudentList {
public :
    StudentList() : _list() {}
    StudentList(const StudentList &s) = delete;
    StudentList(StudentList &&s) noexcept = default;
    virtual ~StudentList() { for (auto &x:_list) delete x; }
    StudentList &operator =(const StudentList &s) = delete;
    StudentList &operator =(StudentList &&s) noexcept;
    Student *operator [](int i) { return _list[i]; }
    const Student *operator [](int i) const { return _list[i]; }

    virtual std::ofstream &write(std::ofstream &out) const = 0;
    virtual std::ifstream &read(std::ifstream &in) = 0;
    virtual std::ofstream &write_b(std::ofstream &out) const = 0;
    virtual std::ifstream &read_b(std::ifstream &in) = 0;
    virtual void show() = 0;

    int add_student(Student *s);
    int delete_student(int num);
    void sort(const cmp &c) { std::sort(_list.begin(), _list.end(), c); }
    int clear();

    Student *get_student(int i) { return _list[i-1]; }
    const Student *get_student(int i) const { return _list[i-1]; }
    Student *locate_student(int id);
    const Student *locate_student(int id) const;
    int get_len() const { return _list.size(); }

protected:
    std::vector<Student *> _list;
};

#endif
