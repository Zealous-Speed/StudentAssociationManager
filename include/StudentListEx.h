#ifndef STULIST_STUDENTLISTEX_H
#define STULIST_STUDENTLISTEX_H
#include <iostream>

#include "StudentList.h"

class StudentListEx: public StudentList {
    friend std::ofstream &operator <<(std::ofstream &out, const StudentListEx &x);
    friend std::ifstream &operator >>(std::ifstream &in, StudentListEx &x);

public:
    StudentListEx() = default;
    StudentListEx(const StudentListEx &) = delete;
    StudentListEx(StudentListEx &&) = default;
    StudentListEx & operator = (const StudentListEx &) = delete;
    StudentListEx & operator = (StudentListEx &&) = default;
    ~StudentListEx() = default;

    std::ofstream &write(std::ofstream &out) const override;
    std::ifstream &read(std::ifstream &in) override;
    std::ofstream &write_b(std::ofstream &out) const override {
        Node *p = const_cast<Node *>(_head.get_next());
        int flag;
        while (p) {
            if (dynamic_cast<Graduate *>(const_cast<Student *>(p->get_stu())))
                flag = 2;
            else flag = 1;
            out.write((char *)&flag, sizeof(int));
            p->get_stu()->write_b(out);
            p = p->get_next();
        }
        flag = -1;
        out.write((char *)&flag, sizeof(int));
        return out;
    }
    std::ifstream &read_b(std::ifstream &in) override {
        Student *p = nullptr;
        int flag;
        in.read((char *)&flag, sizeof(int));
        while (flag != -1) {
            if (flag == 1) p = new Student;
            else p = new Graduate;
            p->read_b(in);
            add_student(p);
            in.read((char *)&flag, sizeof(int));
        }
        return in;
    }
    void show() override {
        std::cout << "学号\t\t姓名\t\t专业\t\t成绩\t\t导师\t\t研究方向\t\t引用计数\n";
        Node *p = _head.get_next();
        while (p) {
            p->get_stu()->show(std::cout);
            if (dynamic_cast<Graduate *>(const_cast<Student *>(p->get_stu())) == nullptr)
                std::cout << '\t' << '\t'<< '\t' << '\t';
            std::cout << '\t' << '\t' << p->get_ref() << '\n';
            p = p->get_next();
        }
    }
};

#endif //STULIST_STUDENTLISTEX_H
