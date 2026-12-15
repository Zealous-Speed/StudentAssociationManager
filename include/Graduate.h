#ifndef STULIST_GRADUATE_H
#define STULIST_GRADUATE_H
#include "Student.h"

class Graduate : public Student{
public:
    Graduate(): Student(), _supervisor(nullptr), _focus(nullptr) {}
    Graduate(int id, const Mystring &name,
        const Mystring &prof, double score,
        const Mystring &supervisor, const Mystring &focus)
    : Student(id, name, prof, score), _supervisor(supervisor), _focus(focus) {}
    Graduate(const Graduate &) = default;
    Graduate(Graduate &&) = default;
    Graduate & operator = (const Graduate &) = default;
    Graduate & operator = (Graduate &&) = default;
    virtual ~Graduate() = default;

    std::ofstream &write(std::ofstream &out) const override;
    std::ifstream &read(std::ifstream &in) override;
    std::ofstream &write_b(std::ofstream &out) const override {
        Student::write_b(out);
        _supervisor.write_b(out);
        _focus.write_b(out);
        return out;
    }
    std::ifstream &read_b(std::ifstream &in) override {
        Student::read_b(in);
        _supervisor.read_b(in);
        _focus.read_b(in);
        return in;
    }
    void show(std::ostream &out) const override {
        Student::show(out);
        out << '\t' << '\t' << _supervisor << '\t' << '\t' << _focus;
    }

    Mystring &get_supervisor() { return _supervisor; }
    const Mystring &get_supervisor() const { return  _supervisor; }
    Mystring &get_focus() { return _focus; }
    const Mystring &get_focus() const { return  _focus; }

    Mystring &set_supervisor(Mystring &supervisor) {
        _supervisor = supervisor;
        return _supervisor;
    }
    Mystring &set_focus(Mystring &focus) {
        _focus = focus;
        return _focus;
    }

private:
    Mystring _supervisor;
    Mystring _focus;
};

#endif //STULIST_GRADUATE_H
