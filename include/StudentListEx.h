#ifndef STULIST_STUDENTLISTEX_H
#define STULIST_STUDENTLISTEX_H
#include <iostream>

#include "StudentList.h"

class StudentListEx: public StudentList {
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
        int flag;
        for (auto p = _list.begin(); p < _list.end(); ++p) {
            if (dynamic_cast<Graduate *>(const_cast<Student *>(*p)))
                flag = 2;
            else flag = 1;
            out.write((char *)&flag, sizeof(int));
            (*p)->write_b(out);
        }
        flag = -1;
        out.write((char *)&flag, sizeof(int));
        return out;
    }
    std::ifstream &read_b(std::ifstream &in) override {
        Student *p = nullptr;
        int flag;
        while (in.read((char *)&flag, sizeof(int)) && flag != -1) {
            if (flag == 1) p = new Student;
            else p = new Graduate;
            p->read_b(in);
            add_student(p);
        }
        return in;
    }
    void show() override {
        std::cout << "学号\t\t姓名\t\t专业\t\t成绩\t\t导师\t\t研究方向\t\t引用计数\n";
        for (auto p = _list.begin(); p < _list.end(); ++p) {
            (*p)->show(std::cout);
            if (dynamic_cast<const Graduate *>(*p) == nullptr)
                std::cout << '\t' << '\t'<< '\t' << '\t';
            std::cout << '\t' << '\t' << (*p)->get_ref() << '\n';
        }
    }
};

#endif //STULIST_STUDENTLISTEX_H
