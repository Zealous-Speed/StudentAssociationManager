#include <cstring>
#include <iostream>
#include <iomanip>
#include "StudentList.h"
#include "Association.h"
using namespace std;

int main() {
    // 文本文件（.txt）操作
    {
        Student s0;
        StudentList s;
        ifstream in("data\\text\\input.txt");
        while (in >> s0)
            s.add_student(s0);
        in.close();
        s.show();
        s.delete_student(102);
        ofstream out("data\\text\\output.txt");
        for (int i = 0; i < s.get_len(); i++)
            out << s[i]->get_stu();
        out.close();
    }
    // 二进制文件（.dat）操作
    {
        Student stu;
        StudentList sl, sl2;
        ifstream in("data\\text\\input.txt");
        while (in >> stu)
            sl.add_student(stu);
        in.close();
        sl.show();

        sl.delete_student(102);
        ofstream out("data\\binary\\test.dat", ios_base::binary);
        for (int i = 0; i < sl.get_len(); i++)
            sl[i]->get_stu().write_b(out);
        out.close();

        ifstream in2("data\\binary\\test.dat", ios_base::binary);
        while (stu.read_b(in2))
            sl2.add_student(stu);
        sl2.show();

        in2.clear();
        in2.seekg(0, ios_base::beg);
        unsigned char j;
        while (in2.read((char *)&j, sizeof(j))) {
            cout << hex << uppercase << setw(2) << setfill('0') << (unsigned int) j << ' ';
            if (j == '\n')
                cout << endl;
        }
    }
    return 0;
}
