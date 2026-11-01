#include<iostream>
#include<iomanip>
#include"StudentList.h"
#include"Association.h"
using namespace std;

int main(){
    Student a(1, "zs", "jsj", 99.9);
    Student b(2, "hrx", "dsj", 100);
    Student c(3, "jml", "jt", 100);
    Student d(4, "zyc", "rj", 100);
    StudentList s;
    s.add_student(a);
    s.add_student(b);
    s.add_student(c);
    s.add_student(d);
    s.show();
    {
        Association vol;
        vol.set_name("zhiyuanzhe");

        vol.add_student(s.get_student(1));
        vol.add_student(s.get_student(2));
        vol.show();
        s.show();

        int i = s.delete_student(1);
        if (i == 0)
            std::cout << "列表为空！\n";
        if (i == 1)
            std::cout << "删除成功！\n";
        if (i == -1)
            std::cout << "未找到该学生！\n";
        if (i == -2)
            std::cout << "学生" << 1 << "被引用，无法删除！\n";

        i = s.delete_student(3);
        if (i == 0)
            std::cout << "列表为空！\n";
        if (i == 1)
            std::cout << "学生" << 3 << "删除成功！\n";
        if (i == -1)
            std::cout << "未找到该学生！\n";
        if (i == -2)
            std::cout << "学生" << 3 << "被引用，无法删除！\n";

        vol.delete_student(2);
        vol.show();        
        s.show();
    }
    s.show();
    return 0;
}