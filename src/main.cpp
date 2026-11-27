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
        in >> s;
        cout << "Text read:\n";
        s.show();
        in.close();

        s.delete_student(102);
        ofstream out("data\\text\\output.txt");
        out << s;
        out.close();
    }
    // 二进制文件（.dat）操作
    {
        Student stu;
        StudentList sl, sl2;
        ifstream in("data\\text\\output.txt");
        in >> sl;
        in.close();
        sl.show();

        sl.delete_student(101);
        ofstream out("data\\binary\\test.dat", ios_base::binary);
        sl.write_b(out);
        out.close();

        ifstream in2("data\\binary\\test.dat", ios_base::binary);
        sl2.read_b(in2);
        cout << "Binary read:\n";
        sl2.show();

        in2.clear();
        in2.seekg(0, ios_base::beg);
        unsigned char j;
        while (in2.read((char *) &j, sizeof(j))) {
            cout << hex << uppercase << setw(2) << setfill('0') << (unsigned int) j << ' ';
            if (j == '\n')
                cout << endl;
        }
    }
    return 0;
}
