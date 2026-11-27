#ifndef _STUDENT
#define _STUDENT
#include "Mystring.h"

class Student {
public:
    Student() : _id(0), _score(0), _name(nullptr), _prof(nullptr) {
    }

    Student(int id, const Mystring &name, const Mystring &prof, double score)
        : _id(id), _name(name), _prof(prof), _score(score) {
    }

    Student(const Student &s) = default;

    Student(Student &&s) noexcept = default;

    ~Student() {
    }

    Student &operator =(const Student &s) = default;

    Student &operator =(Student &&s) noexcept = default;

    friend std::ofstream &operator <<(std::ofstream &out, const Student &x);

    friend std::ifstream &operator >>(std::ifstream &in, Student &x);

    std::ofstream &write_b(std::ofstream &out) const {
        char p = '\n';
        out.write((char *) &_id, sizeof(_id));
        _name.write_b(out);
        _prof.write_b(out);
        out.write((char *) &_score, sizeof(_score));
        out.write(&p, 1);
        return out;
    }

    std::ifstream &read_b(std::ifstream &in) {
        in.read((char *) &_id, sizeof(_id));
        _name.read_b(in);
        _prof.read_b(in);
        in.read((char *) &_score, sizeof(_score));
        in.get();
        return in;
    }

    int get_id() const { return _id; };
    double get_score() const { return _score; };
    const Mystring &get_name() const { return _name; };
    const Mystring &get_prof() const { return _prof; };

    void set_id(int id) { _id = id; }

    Mystring &set_name(const Mystring &name) {
        _name = name;
        return _name;
    }

    Mystring &set_prof(const Mystring &prof) {
        _prof = prof;
        return _prof;
    }

    void set_score(double score) { _score = score; }

private :
    int _id;
    double _score;
    Mystring _name, _prof;
};

class Node {
public :
    Node() : _s(), _ref(0), _next(nullptr) {
    }

    Node(const Student &s) : _s(const_cast<Student &>(s)), _ref(0), _next(nullptr) {
    }

    Node(const Node &s) = delete;

    Node(Node &&s) = delete;

    Node &operator =(const Node &) = delete;

    Node &operator =(Node &&) = delete;

    int get_ref() const { return _ref; }
    const Student &get_stu() const { return _s; }
    const Node *get_next() const { return _next; }

    int increase_ref() { return ++_ref; }
    int decrease_ref() { return --_ref; }
    void set_next(Node *p) { _next = p; }

private :
    int _ref;
    Student _s;
    Node *_next;
};

struct cmp {
    bool operator()(const Student &a, const Student &b) const {
        return a.get_id() < b.get_id();
    }
};

typedef bool (*CMP)(const Student &a, const Student &b);

#endif
