#ifndef _STUDENT
#define _STUDENT
#include "Mystring.h"

class Student {
public:
    Student() : _id(0), _score(0), _name(nullptr), _prof(nullptr), _ref(0) {}
    Student(int id, const Mystring &name, const Mystring &prof, double score)
        : _id(id), _name(name), _prof(prof), _score(score), _ref(0) {}
    Student(const Student &s) = default;
    Student(Student &&s) noexcept = default;
    virtual ~Student() = default;
    Student &operator =(const Student &s) = default;
    Student &operator =(Student &&s) noexcept = default;

    virtual std::ofstream &write(std::ofstream &out) const;
    virtual std::ifstream &read(std::ifstream &in);
    virtual std::ofstream &write_b(std::ofstream &out) const {
        out.write((char *) &_id, sizeof(_id));
        _name.write_b(out);
        _prof.write_b(out);
        out.write((char *) &_score, sizeof(_score));
        return out;
    }
    virtual std::ifstream &read_b(std::ifstream &in) {
        in.read((char *) &_id, sizeof(_id));
        _name.read_b(in);
        _prof.read_b(in);
        in.read((char *) &_score, sizeof(_score));
        return in;
    }
    virtual void show(std::ostream &out) const {
        out << _id << '\t' << '\t';
        out << _name << '\t' << '\t';
        out << _prof << '\t' << '\t';
        out << _score;
    }

    int get_id() const { return _id; };
    double get_score() const { return _score; };
    const Mystring &get_name() const { return _name; };
    const Mystring &get_prof() const { return _prof; };
    int get_ref() const { return _ref; }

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
    int increase_ref() { return ++_ref; }
    int decrease_ref() { return --_ref; }

protected:
    int _id;
    Mystring _name;
    Mystring _prof;
    double _score;
    int _ref;
};

#endif
