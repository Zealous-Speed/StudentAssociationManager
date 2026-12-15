#ifndef STULIST_ASSOCIATIONEX_H
#define STULIST_ASSOCIATIONEX_H
#include <iostream>

#include "Association.h"
#include "StudentListEx.h"

class AssociationEx: public Association {
public:
    AssociationEx() = default;
    AssociationEx(const AssociationEx &) = delete;
    AssociationEx(AssociationEx &&) = delete;
    AssociationEx & operator = (const AssociationEx &) = delete;
    AssociationEx & operator = (AssociationEx &&) = delete;
    ~AssociationEx() = default;

    std::ofstream &write(std::ofstream &out) const override {
        out << _name << ' ';
        for (int i = 0; i < _len; i ++) {
            out << _list[i]->get_stu()->get_id();
            out << ' ';
        }
        return out;
    }
    std::ifstream &read(std::ifstream &in, const StudentListEx &stu) override {
        in >> _name;
        int id;
        while (in >> id) {
            Node *p = const_cast<Node *>(stu.locate_student(id));
            if (p) add_student(p);
        }
        return in;
    }
    std::ofstream &write_b(std::ofstream &out) const override {
        _name.write_b(out);
        for (int i = 0; i < _len; i ++) {
            int id = _list[i]->get_stu()->get_id();
            out.write((char *)&id, sizeof(int));
        }
        return out;
    }
    std::ifstream &read_b(std::ifstream &in, const StudentListEx &stu) override {
        _name.read_b(in);
        int id;
        while (in.read((char *)&id, sizeof(int))) {
            Node *p = const_cast<Node *>(stu.locate_student(id));
            if (p) add_student(p);
        }
        return in;
    }
    void show() override {
        std::cout << "社团名称：" << _name << "，人数："<< _len << '\n';
        std::cout << "学号\t\t姓名\t\t专业\t\t成绩\t\t导师\t\t研究方向\n";
        for (int i = 0; i < _len; i ++) {
            _list[i]->get_stu()->show(std::cout);
            std::cout << '\n';
        }
    }
};

#endif //STULIST_ASSOCIATIONEX_H
