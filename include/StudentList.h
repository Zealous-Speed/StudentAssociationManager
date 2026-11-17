#include"Student.h"
#ifndef _STUDENTLIST
#define _STUDENTLIST

class StudentList{
    public :
        // 默认构造函数：初始化
        StudentList() : _len(0), _head() {}
        StudentList(const StudentList & s) = delete;
        StudentList(StudentList && s) noexcept 
            : _len(s._len), _head() {
                _head.set_next(s._head.get_next());
                s._len = 0;
                s._head.set_next(nullptr);
        }
        ~StudentList() { 
            Node *p = _head.get_next();
            while (p) {
                _head.set_next(p->get_next());
                delete p;
                p = _head.get_next();
            }
        }
        
        StudentList & operator = (const StudentList & s) = delete;
        StudentList & operator = (StudentList && s) noexcept = delete;
        Node * operator [] (const int i);
        const Node * operator [] (const int i) const;

        int add_student(Student &s);
        int delete_student(int num);

        void show();         
        Node* get_student(int i);
        const Node* get_student(int i) const;
        int get_len() { return _len; }

    private :
        Node _head;
        int _len;
};

#endif