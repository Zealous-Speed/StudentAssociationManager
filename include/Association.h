#include"Student.h"
#ifndef _ASSOCIATION
#define _ASSOCIATION

class Association {
    public :
        Association(): Association("") {}
        Association(const char * name): _name(name), _len(0), _size(0), _list(nullptr) {}
        Association(const Association &) = delete;
        Association(Association &&) = delete;
        ~Association() {
            for (int i = 0; i < _len; i ++)
                _list[i]->decrease_ref();
            delete[] _list;
        }

        Association & operator = (const Association &) = delete;
        Association & operator = (Association &&) = delete;
        Student & operator [] (const int i);
        const Student & operator [] (const int i) const;

        void set_name(const char * s) { _name.set_string(s); }

        bool empty() { return !_len; };
        int add_student(Node *p);
        int delete_student(int id);
        void show();
        void Sort(const cmp & c);
        void Sort(CMP c);

    private :
        int _len, _size;
        Mystring _name;
        Node ** _list;
};

#endif