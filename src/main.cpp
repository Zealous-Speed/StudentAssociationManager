#include <iostream>
#include "StudentList.h"
#include "Association.h"
using namespace std;

int main() {
    Student a(1, "zs", "jsj", 99.1);
    Student b(2, "hrx", "dsj", 99.2);
    Student c(3, "jml", "jt", 99.3);
    Student d(4, "zyc", "rj", 99.4);
    StudentList s;
    s.add_student(d);
    s.add_student(b);
    s.add_student(c);
    s.add_student(a);
    s.show();
    {
        Association vol;
        vol.set_name("zhiyuanzhe");

        vol.add_student(s[0]);
        vol.add_student(s[1]);
        vol.add_student(s[2]);
        vol.show();
        cout << vol[0].get_name() << '\n';
        cout << vol[1].get_score() << '\n';

        vol.Sort(cmp());
        vol.show();

        auto more = [](const Student &x, const Student &y) {
            return x.get_score() > y.get_score();
        };
        vol.Sort(more);
        vol.show();
    }
    return 0;
}
