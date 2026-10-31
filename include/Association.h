#include"Student.h"
#ifndef _ASSOCIATION
#define _ASSOCIATION

class Association {
    public :
        Association(): Association("", nullptr, 0) {}
        Association(const char * name, Student * p, int len)
            : _len(len), _name(name), _size(len) {
                if (p == nullptr) 
                    _list = new Student*[1] {nullptr};
                else {
                    Student ** q = new Student*[_len];
                    if (q != nullptr){
                        for (int i = 0; i < _len; i ++)
                            q[i] = &p[i];
                        _list = q;
                    }
                }
            }
        Association(const Association &) = delete;
        Association(Association &&) = delete;
        Association & operator = (const Association &) = delete;
        Association & operator = (Association &&) = delete;
        ~Association() {
            for (int i = 0; i < _len; i ++)
                _list[i]->decrease_ref();
            delete[] _list;
        }

        void set_name(const char * s) { _name.set_string(s); }

        bool empty() { return !_len; };
        int add_student(Student & s);
        int delete_student(int id);
        void show();

    private :
        int _len, _size;
        Mystring _name;
        Student ** _list;
};

#endif