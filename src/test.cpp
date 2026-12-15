#include "AssociationEx.h"
#include "StudentListEx.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#ifndef DATA_DIR
#define DATA_DIR "data"
#endif

using namespace std;
namespace fs = std::filesystem;

namespace {
const fs::path dataDir = DATA_DIR;
const fs::path saveFile = dataDir / "interactive.txt";
using Clubs = list<AssociationEx>;

// 每次读取一整行，避免无效输入影响下一次选择。
string readText(const char *prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            throw ios_base::failure("EOF");
        auto first = line.find_first_not_of(" \t\r");
        if (first != string::npos)
            return line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
        cout << "输入不能为空，请重新输入。\n";
    }
}

template<class T>
T readNumber(const char *prompt, T low, T high) {
    while (true) {
        istringstream input(readText(prompt));
        T value;
        char extra;
        if (input >> value && !(input >> extra) && value >= low && value <= high)
            return value;
        cout << "请输入 " << low << " 到 " << high << " 之间的"
             << (is_integral_v<T> ? "整数" : "数字") << "。\n";
    }
}

int readId() {
    return readNumber("学号：", 1, numeric_limits<int>::max());
}

void showStudent(const Node *node) {
    const Student *s = node->get_stu();
    cout << s->get_id() << "  " << s->get_name() << "  " << s->get_prof()
         << "  成绩 " << s->get_score();
    if (auto g = dynamic_cast<const Graduate *>(s))
        cout << "  导师 " << g->get_supervisor() << "  方向 " << g->get_focus();
    cout << "  已加入 " << node->get_ref() << " 个社团\n";
}

void query(const StudentListEx &students, const Clubs &clubs) {
    int mode = readNumber("1. 全部学生  2. 按学号  3. 按姓名  4. 按专业  0. 返回\n请选择：", 0, 4);
    if (mode == 0) return;
    int id = mode == 2 ? readId() : 0;
    string key;
    if (mode >= 3) key = readText("请输入关键词：");

    int count = 0;
    for (auto p = students.get_student(1); p; p = p->get_next()) {
        const Student *s = p->get_stu();
        if (mode == 2 && s->get_id() != id) continue;
        if (mode == 3 && string(s->get_name().get_string()).find(key) == string::npos) continue;
        if (mode == 4 && string(s->get_prof().get_string()).find(key) == string::npos) continue;
        showStudent(p);
        ++count;
        if (mode == 2) {
            for (const auto &club : clubs)
                for (int i = 0; i < club.get_len(); ++i)
                    if (club[i] == p) cout << "  · " << club.get_name() << '\n';
        }
    }
    cout << "共找到 " << count << " 名学生。\n";
}

bool enterStudent(StudentListEx &students, bool edit) {
    int id = readId();
    Node *node = students.locate_student(id);
    if (edit && !node) {
        cout << "未找到该学生。\n";
        return false;
    }
    if (!edit && node) {
        cout << "学号已存在，请使用修改功能。\n";
        return false;
    }
    if (edit) {
        showStudent(node);
        cout << "请重新录入完整信息，学号和社团关系将保留。\n";
    }
    int type = readNumber("1. 普通学生  2. 研究生  0. 取消\n请选择：", 0, 2);
    if (!type) return false;
    string name = readText("姓名：");
    string major = readText("专业：");
    double score = readNumber("成绩（0~100）：", 0.0, 100.0);

    unique_ptr<Student> student;
    if (type == 1) {
        student = make_unique<Student>(id, name.c_str(), major.c_str(), score);
    } else {
        string teacher = readText("导师：");
        string focus = readText("研究方向：");
        student = make_unique<Graduate>(id, name.c_str(), major.c_str(), score,
                                        teacher.c_str(), focus.c_str());
    }
    // 社团持有的是 Node*，修改时只替换节点内的学生。
    if (edit) {
        delete node->set_stu(student.release());
    } else {
        students.add_student(student.get());
        student.release();
    }
    cout << (edit ? "修改成功。\n" : "录入成功。\n");
    return true;
}

bool removeStudent(StudentListEx &students) {
    int id = readId();
    Node *p = students.locate_student(id);
    if (!p) {
        cout << "未找到该学生。\n";
        return false;
    }
    showStudent(p);
    if (p->get_ref()) {
        cout << "请先退出所有社团，再删除学生。\n";
        return false;
    }
    if (!readNumber("确认删除？1. 确认  0. 取消：", 0, 1)) return false;
    students.delete_student(id);
    cout << "已删除学生。\n";
    return true;
}

bool createClub(Clubs &clubs) {
    string name = readText("社团名称：");
    for (const auto &club : clubs) {
        if (club.get_name().get_string() == name) {
            cout << "该社团已存在。\n";
            return false;
        }
    }
    clubs.emplace_back().set_name(name.c_str());
    cout << "已创建社团「" << name << "」。\n";
    return true;
}

void manageClubs(StudentListEx &students, Clubs &clubs, bool &dirty) {
    if (clubs.empty()) {
        cout << "暂无社团，请先创建。\n";
        return;
    }
    int count = 0;
    for (const auto &club : clubs)
        cout << ++count << ". " << club.get_name() << "（" << club.get_len() << " 人）\n";
    int index = readNumber("选择社团编号（0 返回）：", 0, count);
    if (!index) return;
    auto club = next(clubs.begin(), index - 1);
    while (true) {
        cout << "\n「" << club->get_name() << "」  成员 " << club->get_len() << " 人\n"
             << "1. 查看成员  2. 加入社团  3. 退出社团  4. 解散社团  0. 返回\n";
        switch (readNumber("请选择：", 0, 4)) {
            case 0: return;
            case 1:
                if (club->empty()) cout << "暂无成员。\n";
                for (int i = 0; i < club->get_len(); ++i)
                    showStudent((*club)[i]);
                break;
            case 2: {
                Node *p = students.locate_student(readId());
                if (!p) cout << "学号不存在，请先录入学生。\n";
                else if (!club->add_student(p)) cout << "该学生已在本社团。\n";
                else {
                    dirty = true;
                    cout << p->get_stu()->get_name() << " 已加入社团。\n";
                }
                break;
            }
            case 3:
                if (club->delete_student(readId()) > 0) {
                    dirty = true;
                    cout << "已退出社团。\n";
                } else cout << "该学生不在本社团。\n";
                break;
            case 4:
                if (readNumber("解散后保留学生档案。1. 确认  0. 取消：", 0, 1)) {
                    clubs.erase(club);
                    dirty = true;
                    cout << "社团已解散。\n";
                    return;
                }
        }
    }
}

// 学生表沿用原项目的文本格式，之后记录社团数及每个社团的人数、名称和学号。
bool save(const StudentListEx &students, const Clubs &clubs) {
    fs::path temp = saveFile;
    temp += ".tmp";
    ofstream out(temp);
    out << setprecision(numeric_limits<double>::max_digits10);
    students.write(out);
    out << '\n' << clubs.size() << '\n';
    for (const auto &club : clubs) {
        out << club.get_len() << ' ';
        club.write(out);
        out << '\n';
    }
    out.close();
    error_code error;
    if (out) fs::rename(temp, saveFile, error);
    if (!out || error) {
        cout << "保存失败，请检查 data 目录及写入权限。\n";
        return false;
    }
    cout << "已保存到 data/interactive.txt。\n";
    return true;
}

bool load(StudentListEx &students, Clubs &clubs) {
    if (!fs::exists(saveFile)) {
        ifstream roster(dataDir / "studentlist/test.txt");
        ifstream members(dataDir / "association/test.txt");
        if (!roster) {
            cout << "未找到样例，从空名单开始。\n";
            return true;
        }
        roster.exceptions(ios::failbit | ios::badbit);
        students.read(roster);
        if (members) clubs.emplace_back().read(members, students);
        cout << "已载入样例。保存时将另建交互存档。\n";
        return true;
    }
    ifstream in(saveFile);
    in.exceptions(ios::failbit | ios::badbit);
    students.read(in);
    int count;
    in >> count;
    if (count < 0) return false;
    for (int i = 0; i < count; ++i) {
        int size;
        Mystring name;
        in >> size;
        in >> name;
        if (size < 0 || size > students.get_len()) return false;
        auto &club = clubs.emplace_back();
        club.set_name(name.get_string());
        for (int j = 0; j < size; ++j) {
            int id;
            in >> id;
            Node *p = students.locate_student(id);
            if (!p || !club.add_student(p)) return false;
        }
    }
    cout << "已载入上次保存的数据。\n";
    return true;
}

int run() {
    // 先创建学生表，退出时让社团先析构并释放引用。
    StudentListEx students;
    Clubs clubs;
    cout << "========== 学生社团管理系统 ==========\n";
    if (!load(students, clubs)) {
        cerr << "存档中的社团信息有误，已停止读取。\n";
        return 1;
    }
    bool dirty = false;
    while (true) {
        cout << "\n学生 " << students.get_len() << " 人  |  社团 " << clubs.size()
             << " 个" << (dirty ? "  |  有未保存的修改" : "") << '\n'
             << "--------------------------------------\n"
             << "1. 录入学生        2. 删除学生\n"
             << "3. 查询学生        4. 修改学生\n"
             << "5. 创建社团        6. 社团管理\n"
             << "7. 保存数据        0. 退出系统\n";
        switch (readNumber("请选择：", 0, 7)) {
            case 1: if (enterStudent(students, false)) dirty = true; break;
            case 2: if (removeStudent(students)) dirty = true; break;
            case 3: query(students, clubs); break;
            case 4: if (enterStudent(students, true)) dirty = true; break;
            case 5: if (createClub(clubs)) dirty = true; break;
            case 6: manageClubs(students, clubs, dirty); break;
            case 7: if (save(students, clubs)) dirty = false; break;
            case 0:
                if (dirty) {
                    int choice = readNumber("1. 保存并退出  2. 放弃修改  0. 返回：", 0, 2);
                    if (!choice || (choice == 1 && !save(students, clubs))) break;
                }
                cout << "再见！\n";
                return 0;
        }
    }
}
} // namespace

int main() {
#ifdef _WIN32
    auto inputCP = GetConsoleCP();
    auto outputCP = GetConsoleOutputCP();
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    int result = 1;
    try {
        result = run();
    } catch (const exception &e) {
        if (cin.eof()) {
            cout << "\n输入已结束，未保存的修改不会写入文件。\n";
            result = 0;
        } else {
            cerr << "读取数据失败，请检查存档或样例文件。\n" << e.what() << '\n';
        }
    }
#ifdef _WIN32
    cout.flush();
    if (inputCP) SetConsoleCP(inputCP);
    if (outputCP) SetConsoleOutputCP(outputCP);
#endif
    return result;
}
