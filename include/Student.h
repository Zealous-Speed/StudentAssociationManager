#include"Mystring.h"
#ifndef _STUDENT
#define _STUDENT

class Student {
    public:
        Student(): _id(0), _score(0), _name(nullptr), _prof(nullptr), _ref(0) {}
        Student(int id, const Mystring & name, const Mystring & prof, double score)
            : _id(id), _name(name), _prof(prof), _score(score), _ref(0) {}
        Student(const Student & s) = default;
        Student(Student && s) noexcept = default;
        Student & operator = (const Student & s) = default;
        Student & operator = (Student && s) noexcept = default;
        ~Student() {}

        int get_id() const { return _id; };
        double get_score() const { return _score; };
        const Mystring & get_name() const { return _name; };
        const Mystring & get_prof() const { return _prof; };
        int get_ref() const { return _ref; }

        void set_id(int id) { _id = id; }
        Mystring& set_name(const Mystring& name) {
            _name = name;
            return _name;
        }
        Mystring& set_prof(const Mystring& prof) {
            _prof = prof;
            return _prof;
        }
        void set_score(double score) { _score = score; }
        int increase_ref() { return ++ _ref; }
        int decrease_ref() { return -- _ref; }

    private :
        int _id;
        int _ref;
        double _score;
        Mystring _name, _prof;
};

#endif