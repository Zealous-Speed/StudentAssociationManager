#ifndef _ASSOCIATION
#define _ASSOCIATION
#include "StudentListEx.h"
#include "Node.h"

class Association {
public :
    Association() : Association("") {}
    Association(const char *name) : _name(name), _len(0), _size(0), _list(nullptr) {}
    Association(const Association &) = delete;
    Association(Association &&) = delete;
    virtual ~Association() {
        for (int i = 0; i < _len; i++)
            _list[i]->decrease_ref();
        delete[] _list;
    }

    Association &operator =(const Association &) = delete;
    Association &operator =(Association &&) = delete;
    Node *operator [](int i);
    const Node *operator [](int i) const;

    virtual std::ofstream &write(std::ofstream &out) const = 0;
    virtual std::ifstream &read(std::ifstream &in, const StudentListEx &stu) = 0;
    virtual std::ofstream &write_b(std::ofstream &out) const = 0;
    virtual std::ifstream &read_b(std::ifstream &in, const StudentListEx &stu) = 0;
    virtual void show() = 0;

    void set_name(const char *s) { _name.set_string(s); }
    int add_student(Node *p);
    int delete_student(int id);
    int clear();

    bool empty() { return !_len; }
    int get_len() const { return _len; }
    const Mystring & get_name() const { return _name; }

protected :
    int _len, _size;
    Mystring _name;
    Node **_list;
};

#endif
