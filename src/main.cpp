#include <iostream>

#include "AssociationEx.h"
#include "StudentListEx.h"
using namespace std;

int main() {
    // 文本文件操作
    {
        StudentListEx s;
        ifstream in_s("data/studentlist/test.txt");
        s.read(in_s);
        in_s.close();
        s.show();
        s.delete_student(104);
        s.show();
        ofstream out_s("data/studentlist/test.txt");
        s.write(out_s);
        out_s.close();

        AssociationEx v;
        v.set_name("volunteers");
        v.add_student(s[0]);
        v.add_student(s[1]);
        v.show();
        s.show();
        ofstream out_a("data/association/test.txt");
        v.write(out_a);
        out_a.close();

        int i = s.clear();
        if (i == 0)
            cout << "无法清空学生列表，请先清空引用！\n";
        else cout << "已清空学生列表！\n";
        v.clear();
        i = s.clear();
        if (i == 0)
            cout << "无法清空学生列表，请先清空引用！\n";
        else cout << "已清空学生列表！\n";
    }
    // 二进制文件操作
    {
        StudentListEx s;
        ifstream in_s("data/studentlist/test.dat", ios::binary);
        s.read_b(in_s);
        in_s.close();

        AssociationEx v;
        ifstream in_a("data/association/test.dat", ios::binary);
        v.read_b(in_a, s);
        in_a.close();

        s.show();
        v.show();
    }
    return 0;
}
