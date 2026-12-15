# StudentAssociationManager · 学生社团管理系统

用 C++20 编写的控制台程序，管理普通学生、研究生和社团成员关系。一名学生可以加入多个社团。修改学生资料后，各社团的成员名单会同步显示新信息。

## 编译与运行

在 CLion 中打开本目录，加载 [CMakeLists.txt](CMakeLists.txt)，选择 **`interactive`** 运行。

也可以使用 Windows PowerShell。安装 CMake 3.20 或更高版本，确保终端能找到 MinGW 的 `g++` 和 `mingw32-make`，然后在本 README 所在的 `Association` 目录执行以下命令。

```powershell
cmake -S . -B build/interactive -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/interactive --target interactive
.\bin\Debug\interactive.exe
```

| CMake 目标 | 入口 | 用途 |
| --- | --- | --- |
| `interactive` | [src/test.cpp](src/test.cpp) | 中文交互菜单，管理学生和多个社团，独立保存进度 |
| `app` | [src/main.cpp](src/main.cpp) | 演示文本读写、引用计数和二进制读取 |

> **运行 `app` 会改写两个 `test.txt` 样例文件。** 它使用相对路径，请将工作目录设为项目根目录。日常操作请选择 `interactive`。

如果 `app` 或 `club.show()` 的中文表头出现乱码，可将运行控制台的输出编码设为 GBK。项目中部分头文件使用 GBK，而 `interactive` 的菜单使用 UTF-8。

## 菜单操作

首次启动时，随项目提供的样例包含 4 名学生和 1 个社团 `volunteers`。按提示逐项输入，每次按回车确认。

| 选项 | 功能 | 操作说明 |
| --- | --- | --- |
| 1 | 录入学生 | 学号为唯一正整数，成绩范围为 0～100。研究生还需填写导师和研究方向 |
| 2 | 删除学生 | 输入学号并确认。已加入社团的学生须先退出所有社团 |
| 3 | 查询学生 | 查看全部学生，按学号精确查询，或按姓名、专业关键词搜索。按学号查询还会列出所属社团 |
| 4 | 修改学生 | 重新录入学生类型和资料，保留学号及社团关系 |
| 5 | 创建社团 | 输入非空且不重复的社团名称 |
| 6 | 社团管理 | 选择社团后，可查看成员、按学号入社或退社、解散社团。解散后保留学生档案 |
| 7 | 保存数据 | 将学生、社团及成员关系写入 `data/interactive.txt` |
| 0 | 退出系统 | 有未保存的修改时，可选择保存并退出、放弃修改或返回菜单 |

### 让一名学生加入两个社团

使用初始样例时，学号 `101` 的学生已加入 `volunteers`。下表中每个箭头表示按回车后输入下一项。

| 输入顺序 | 预期结果 |
| --- | --- |
| `5` → `摄影社` | 创建摄影社，编号为 2 |
| `6` → `2` → `2` → `101` → `0` | 选择摄影社，添加成员 101，返回主菜单 |
| `3` → `2` → `101` | 显示“已加入 2 个社团”，并列出 `volunteers` 和摄影社 |
| `2` → `101` | 程序提示“请先退出所有社团，再删除学生。” |
| `0` → `2` | 放弃本次修改并退出。若要保留修改，改选 `0` → `1` |

## 类与操作速查

| 想了解的操作 | 对应实现 |
| --- | --- |
| [Mystring](#mystring) · 管理字符数组、深拷贝、移动、拼接与比较 | [Mystring.h](include/Mystring.h)、[Mystring.cpp](src/Mystring.cpp)、[textfile_op.cpp](src/textfile_op.cpp) |
| [Student](#student) · 录入、修改、显示基本资料 | [Student.h](include/Student.h) |
| [Graduate](#graduate) · 添加导师和研究方向，按实际类型显示 | [Graduate.h](include/Graduate.h) |
| [StudentList](#studentlist) · 管理节点，按位置或学号查找，删除与清空 | [Node.h](include/Node.h)、[StudentList.h](include/StudentList.h)、[StudentList.cpp](src/StudentList.cpp)、[StudentListEx.h](include/StudentListEx.h) |
| [Association](#association) · 管理社团成员、扩容、维护引用计数 | [Association.h](include/Association.h)、[Association.cpp](src/Association.cpp)、[AssociationEx.h](include/AssociationEx.h) |
| [文件读写](#文件读写) · 保存学生、区分类型、恢复社团关系 | [Mystring.h](include/Mystring.h)、[Mystring.cpp](src/Mystring.cpp)、[textfile_op.cpp](src/textfile_op.cpp)|

下文的 C++ 片段可以分别放进 `main()` 运行。示例源文件需包含 `#include "AssociationEx.h"`，编译时链接项目中的 `association_core` 静态库。

## Mystring

学生的姓名和专业、研究生的导师和研究方向、社团名称都使用 `Mystring`。这个类把动态字符数组的申请、复制和释放集中在一起，因此 `Student` 和 `Graduate` 可以使用默认的拷贝与移动操作。

### 字符数组与长度

`_start` 指向动态分配的字符数组，`_len` 记录字符串的字节数，不包含末尾的 `'\0'`。例如 `Mystring name("Li Bo")` 中的空格也占一个字节，数组实际占用 6 个字节。

```text
下标         0     1     2     3     4     5
_start ──► ['L'] ['i'] [' '] ['B'] ['o'] ['\0']
_len = 5
```

默认构造函数委托给 `Mystring(nullptr)`，分配一个只含 `'\0'` 的字符数组。传入有效的 C 字符串时，构造函数用 `strlen` 计算长度，申请 `_len + 1` 个字节，再用 `strcpy` 连同结束符一起复制。析构函数用 `delete[] _start` 释放数组。

### 深拷贝与移动

同样是把 `a` 的内容交给 `b`，构造和赋值的区别在于 `b` 是否已经拥有一块需要释放的内存。

| 操作 | 写法 | 内部处理 |
| --- | --- | --- |
| 拷贝构造 | `Mystring b(a);` | 为 `b` 分配独立数组，复制 `a` 的长度和内容 |
| 拷贝赋值 | `b = a;` | 检查自赋值，先申请新数组，再释放 `b` 的旧数组并复制内容 |
| 移动构造 | `Mystring b(std::move(a));` | `b` 接管原数组和长度，`a` 获得一个新的空字符串 |
| 移动赋值 | `b = std::move(a);` | 检查自赋值，释放 `b` 的旧数组，再接管 `a` 的数组并将 `a` 重置为空串 |

拷贝完成后，修改 `b` 不会影响 `a`。移动完成后，`a.get_length()` 为 0，仍可重新赋值或追加内容。两个对象离开作用域时各自释放当前持有的数组。

### 替换、拼接与比较

- **替换**。`set_string(p)` 保存旧数组地址，复制新内容后释放旧数组。省略参数或传入 `nullptr` 会清空字符串。`Association::set_name()` 就通过这个函数设置社团名称。
- **拼接**。`append(const char *p)` 先统计追加内容的长度 `delta`，申请 `_len + delta + 1` 个字节，依次复制原内容、新内容和结束符，再更新长度并释放旧数组。`append(Mystring &s)` 将 `s._start` 交给同一个函数处理。两个重载都返回 `*this`，可以连续调用。
- **比较**。`operator==` 先比较长度，再逐字节比较内容。两份独立拷贝即使数组地址不同，也可以相等。
- **访问**。`get_length()` 返回字节数。`get_string()` 和显式转换 `static_cast<const char *>(s)` 返回内部数组的只读指针。调用者无需释放该指针，替换或拼接后应重新获取。

### 示例：复制社团名，再拼接和移动

使用 `std::move` 时，在源文件开头加上 `#include <utility>`。

```cpp
Mystring original("Photo");
Mystring copy = original;
Mystring suffix("Club");
copy.append(" ").append(suffix);

Mystring club(std::move(copy));
copy.set_string("Music");
std::cout << original << '\n';                   // Photo
std::cout << club << ' ' << club.get_length() << '\n';  // Photo Club 10
std::cout << copy << '\n';                       // Music
std::cout << (club == Mystring("Photo Club")) << '\n';  // 1
```

### 显示与保存同一个字符串

上例中的 `club` 输出到控制台时显示 `Photo Club`，直接写入 `std::ofstream` 文本流时保存为 `10 Photo Club`。调用 `write_b()` 时先写入整数长度 10，再写入含结束符的 11 个字节。读取时如何利用长度保留中间的空格，见[文件读写](#文件读写)。

## Student

### 普通学生的构造与访问

`Student` 既能单独表示普通学生，也是 `Graduate` 的基类。无参构造函数把学号和成绩设为 0，姓名和专业设为空字符串，供读取文件时先创建对象再填入资料。手动录入时，程序用带参构造函数一次性初始化四个字段。

| 成员 | 类型 | 含义 | 读取 / 修改 |
| --- | --- | --- | --- |
| `_id` | `int` | 学号，也是社团文件中关联学生的依据 | `get_id()` / `set_id()` |
| `_name` | `Mystring` | 姓名 | `get_name()` / `set_name()` |
| `_prof` | `Mystring` | 专业 | `get_prof()` / `set_prof()` |
| `_score` | `double` | 成绩 | `get_score()` / `set_score()` |

```cpp
Student student(102, "hrx", "dsj", 99.2);
student.set_score(96.5);
student.show(std::cout);  // 依次输出学号、姓名、专业、成绩
```

### 录入与修改如何生效

[交互程序](src/test.cpp)的 `enterStudent()` 同时处理录入和修改。录入时先用 `locate_student(id)` 查重，再读取学生类型和资料。**学号唯一、成绩在 0～100 之间是交互层执行的检查**，直接调用构造函数或 `set_score()` 不会触发这些检查。

修改时，程序保留原学号，用新资料构造一个学生对象，再调用 `node->set_stu(...)`。该函数返回旧的 `Student*`，调用者负责释放它。节点本身的地址、后继指针和引用计数都没变，已经加入的社团也就能看到新资料。用这种方式还可以把普通学生改为研究生。

## Graduate

### 继承与重写

`Graduate` 公有继承 `Student`。带参构造函数先调用 `Student(id, name, prof, score)` 初始化公共字段，再初始化导师 `_supervisor` 和研究方向 `_focus`。这两个字段都使用 `Mystring`，分别通过 `get_supervisor()` 和 `get_focus()` 读取。

| 操作 | 先处理公共字段 | 再处理研究生字段 |
| --- | --- | --- |
| 显示 | `Student::show(out)` | 追加导师和研究方向 |
| 写入 | `Student::write(out)` 或 `Student::write_b(out)` | 依次写入导师和研究方向 |
| 读取 | `Student::read(in)` 或 `Student::read_b(in)` | 按写入顺序读回两个字段 |

### 通过基类指针访问研究生

```cpp
Graduate graduate(101, "zs", "jsj", 99.1, "ww", "cv");
const Student *student = &graduate;
student->show(std::cout);  // 调用 Graduate::show，末尾还有 ww 和 cv
```

链表节点统一保存 `Student*`。调用虚函数时，C++ 根据对象的实际类型选择对应实现。`Student` 的析构函数也是虚函数，因此节点通过基类指针释放研究生对象时，会先析构 `Graduate`，再析构 `Student`。

`StudentListEx::show()` 和 `AssociationEx::show()` 都会调用学生的虚函数 `show()`。交互菜单另用 `showStudent()` 排版，它通过 `dynamic_cast<const Graduate *>` 判断是否需要显示导师和研究方向，并附上学生已加入的社团数。

## StudentList

### 带头节点的单链表

`StudentList` 实现链表操作，显示和文件读写留给派生类 `StudentListEx`。因此程序创建的是 `StudentListEx` 对象。`_head` 是不存放学生的头节点，`_len` 只统计实际学生人数。以样例中的前两名学生为例，链表和学生对象的关系如下。

```text
_head ──► Node A ──► Node B ──► ...
            │           │
            ▼           ▼
        Graduate     Student
         id 101       id 102
```

每个 `Node` 用 `_s` 指向自己负责释放的学生对象，用 `_next` 串起下一个节点，用 `_ref` 记录当前有多少个社团引用这个节点。把学生加入学生表时，`_ref` 初始为 0。

### 添加、查找与遍历

- **添加**时，`add_student(Student *s)` 创建一个节点。空表直接把它挂到 `_head` 后面，非空表从首节点走到表尾再连接，最后将 `_len` 加一。插入成功后，学生对象由节点负责释放。不要把局部对象的地址传进去，也不要把同一个指针交给两个节点。
- **查找**时，先区分下标、链表位置和学号。假设 `students` 的第一名学生是 101，下面三种写法会找到同一个节点。

| 调用 | 查找依据 | 边界行为 |
| --- | --- | --- |
| `students[0]` | 从 0 开始的学生下标，内部调用 `get_student(1)` | 下标越界会执行 `exit(1)` |
| `students.get_student(1)` | 从头节点开始走 1 步 | 参数 0 返回头节点，超出链表返回 `nullptr` |
| `students.locate_student(101)` | 逐个比较学号 | 返回第一个匹配节点，找不到返回 `nullptr` |

交互版的 `query()` 从 `get_student(1)` 开始，用 `get_next()` 顺序遍历。按姓名或专业查询时，用 `std::string::find` 匹配关键词。按学号查询时，还会遍历各社团的成员指针，列出引用该节点的社团。

### 删除、清空与析构

`delete_student(id)` 从头节点出发，寻找目标节点的**前驱**。找到后先检查目标的引用计数。若允许删除，就让前驱跳过目标，指向目标的后继，然后释放目标节点并将 `_len` 减一。头节点使删除第一名学生也能沿用这套步骤。

| 返回值 | `StudentList::delete_student(id)` 的结果 |
| --- | --- |
| `1` | 已删除学生及其节点 |
| `0` | 学生表为空 |
| `-1` | 表中没有该学号 |
| `-2` | 学生仍被社团引用，保留原记录 |

`clear()` 分两遍执行。第一遍检查所有节点的引用计数，只要有一个非零就返回 `0`，整张表保持原样。全部通过后，第二遍逐个释放节点，把 `_len` 归零并返回 `1`。

析构函数则直接释放所有节点。**学生表必须比引用它的社团活得更久。** `run()` 先声明学生表，再声明社团容器。离开作用域时，社团先析构并减少引用计数，学生表最后释放链表。

### 移动构造与移动赋值

学生表禁用拷贝，避免两个表同时负责释放同一条链表。移动构造通过 `_head(std::move(s._head))` 接管链表，`Node` 的移动构造函数将源头节点的 `_next` 置空，`StudentList` 再把源表的 `_len` 归零。源头节点仍会随源对象析构。

移动赋值使用 `std::swap` 交换两个表的头节点和长度。如果目标表原来有学生，赋值后这些学生会转交给源表。因此，移动赋值后的源表可能仍有数据。

## Association

### 一个社团怎样保存成员

`Association` 管理一个社团，`AssociationEx` 实现成员显示和文件读写。交互程序通过 `std::list<AssociationEx>` 保存多个社团。创建社团时，`createClub()` 检查名称是否重复，再调用 `emplace_back()` 和 `set_name()`。

每个社团用 `_name` 保存名称，`_list` 是动态分配的 `Node*` 数组，`_len` 是当前人数，`_size` 是已分配的容量。两个社团可以保存同一个节点地址，学生资料在链表中只存一份。

```text
volunteers._list[0] ──┐
                      ├──► Node A (_ref = 2) ──► Graduate (101)
摄影社._list[0] ───────┘
```

### 加入、退出与解散

1. **加入社团**。菜单先通过 `students.locate_student(id)` 找到有效节点，再交给 `club.add_student(p)`。社团逐个比较节点地址，重复入社返回 `0`。若数组已满，就新建容量增加 10 的数组，复制已有指针并释放旧数组。最后追加节点指针，调用 `increase_ref()`，人数加一并返回 `1`。
2. **查看成员**。`club[i]` 直接访问数组中的第 `i` 个指针，下标从 0 开始。程序通过 `get_stu()` 取得学生资料。使用下标前需要检查 `i < club.get_len()` 且 `i >= 0`，越界会退出程序。
3. **退出社团**。`club.delete_student(id)` 按学号定位成员，调用 `decrease_ref()`，把后续指针依次左移一位，人数减一。学生档案继续留在学生表中。
4. **清空或解散**。`club.clear()` 逐个减少引用计数，释放指针数组，将 `_list` 置空，人数和容量归零，保留社团名称。菜单中的“解散社团”调用 `clubs.erase(club)`，社团对象析构时解除全部成员关系，社团本身也从列表中移除。

| `Association::delete_student(id)` 返回值 | 含义 |
| --- | --- |
| 正整数 `i + 1` | 退社成功，返回成员原来从 1 开始的位置 |
| `0` | 社团非空，但找不到该学号 |
| `-1` | 社团为空 |

### 跟踪学号 101 的引用计数

下面从一个新建的学生表开始。示例中的 `p` 在最后一次成功删除后失效，不能继续访问。

```cpp
StudentListEx students;
students.add_student(new Graduate(101, "zs", "jsj", 99.1, "ww", "cv"));
Node *p = students.locate_student(101);

AssociationEx volunteers, photo;
volunteers.set_name("volunteers");
photo.set_name("photo");
volunteers.add_student(p);       // _ref 变为 1
photo.add_student(p);            // _ref 变为 2
photo.add_student(p);            // 重复加入返回 0，_ref 仍为 2
students.delete_student(101);    // 返回 -2，不能删除
photo.delete_student(101);       // 退出 photo，_ref 变为 1
volunteers.clear();              // _ref 变为 0
students.delete_student(101);    // 返回 1，释放节点和研究生对象
```

## 文件读写

### 文件用途与加载顺序

| 文件 | 内容 | 使用方式 |
| --- | --- | --- |
| [data/studentlist/test.txt](data/studentlist/test.txt) | 带类型标记的学生表 | 交互版无存档时先读这个文件，打不开时从空名单开始 |
| [data/association/test.txt](data/association/test.txt) | 一个社团的名称和成员学号 | 有学生样例后再读，找不到文件时保留学生表 |
| [学生二进制样例](data/studentlist/test.dat)、[社团二进制样例](data/association/test.dat) | 与文本样例对应的两类二进制记录 | `app` 用 `std::ios::binary` 打开并调用 `read_b()` |
| `data/interactive.txt` | 学生表和全部社团 | 交互版优先加载，首次保存时创建 |

**先读学生表，再读社团。** 磁盘上用学号表示成员关系。重新运行程序时，学生对象和节点地址会重新分配，社团要靠学号找到本次运行中的节点。每次成功调用 `add_student(Node*)` 都会恢复一份引用，因此文件里不需要保存 `_ref` 或内存地址。

### 1. Mystring 如何保存带空格的字符串

[文本读写实现](src/textfile_op.cpp)为 `Mystring` 提供了不同的输出重载。`std::cout << name` 只显示内容，`std::ofstream` 直接写入 `name` 时会先写字节数和一个空格，再写内容。例如 `5 Li Bo` 表示字符串 `Li Bo`，中间的空格也占一个字节。

读取时，`operator>>` 先取得长度 `_len`，为字符数组分配 `_len + 1` 个字节，跳过一个分隔符，再用 `read()` 读取指定长度，最后补上 `'\0'`。长度按字节计算，手动修改中文内容时也要更新长度。

### 2. 学生表如何区分普通学生和研究生

以下两条记录取自学生样例。末尾的 `-1` 表示学生表结束。

```text
2 101 2 zs 3 jsj 99.1 2 ww 2 cv
1 102 3 hrx 3 dsj 99.2
-1
```

| 字段 | 第一条记录 | 第二条记录 |
| --- | --- | --- |
| 类型标记 | `2`，研究生 | `1`，普通学生 |
| 学号 | `101` | `102` |
| 姓名、专业 | `2 zs`、`3 jsj` | `3 hrx`、`3 dsj` |
| 成绩 | `99.1` | `99.2` |
| 导师、研究方向 | `2 ww`、`2 cv` | 无，成绩后即结束 |

**写入**时，`StudentListEx::write()` 遍历链表，用 `dynamic_cast` 判断学生类型，先输出类型标记，再通过 `p->get_stu()->write(out)` 写入对象字段。整张表写完后输出 `-1`。单独调用 `Student::write()` 或 `Graduate::write()` 只写字段，类型标记由学生表负责。

**读取**时，`StudentListEx::read()` 先读标记。遇到 `-1` 就停止，遇到 `1` 就创建 `Student`，其余标记按 `Graduate` 处理，约定的研究生标记是 `2`。随后调用对象的 `read()` 读取字段，再通过 `add_student()` 追加到链表。读取前不会自动清空旧表，重复读入同一份文件会追加重复记录。

### 3. 单个社团如何恢复成员关系

[社团样例](data/association/test.txt)中只有一条记录。

```text
10 volunteers 101 102
```

`10` 是 `volunteers` 的字节长度，后面的 `101` 和 `102` 是两个学号。`AssociationEx::write()` 写完名称后依次输出学号。`read(in, students)` 先读社团名，再循环读取学号直到流中没有可读的整数。每读到一个学号就调用 `locate_student()`，找到节点后再调用 `add_student()`。单社团读取会跳过找不到的学号。

### 4. 交互版如何在一个文件中保存多个社团

单社团读取会一直读到文件末尾。为区分相邻社团，[test.cpp](src/test.cpp) 中的 `save()` 在学生表结束标记后写入社团总数，并在每个社团前写入成员数，再调用 `club.write(out)` 输出名称和学号。

下面是一份精简的完整存档，包含两名学生和两个社团。第一行的 `2` 是学生类型，`-1` 后单独一行的 `2` 是社团总数。

```text
2 101 2 zs 3 jsj 99.5 2 ww 2 cv
1 102 3 hrx 3 dsj 96
-1
2
2 10 volunteers 101 102
1 5 photo 101
```

`load()` 先调用 `students.read(in)`，再逐个读取社团。第一行社团记录的 `2 10` 表示有 2 名成员、社团名占 10 字节。读取两个学号后，下一项就是第二个社团的人数。加载完成后，101 的引用计数为 2，102 的引用计数为 1。交互存档中若出现未知学号或同一社团内的重复成员，加载会失败。

选择菜单 `7` 或“保存并退出”时，程序先写 `data/interactive.txt.tmp`，关闭文件并确认写入成功后，再用它替换 `data/interactive.txt`。若要重新体验样例，退出程序后将正式存档改名备份，再次启动即可。CMake 为交互版指定源码目录下的 `data/`，移动项目后需重新配置并编译。

### 5. 二进制读写与文本读写的区别

`write_b()` 和 `read_b()` 沿用相同的字段顺序，使用文件流的 `write()` 和 `read()` 直接处理字节。学生表和单社团各用一个文件，交互版的多社团存档只使用文本格式。

| 数据 | 文本格式 | 二进制格式 |
| --- | --- | --- |
| 类型、学号、结束标记 | 可读数字，如 `101`、`-1` | 原生 `int` 的 `sizeof(int)` 个字节 |
| 成绩 | 十进制数字 | 原生 `double` 的 `sizeof(double)` 个字节 |
| `Mystring` | 字节数、空格、字符串内容 | 原生 `int` 长度，随后写入 `_len + 1` 个字节，包含结尾的 `'\0'` |
| 单个社团 | 名称后跟空格分隔的学号 | 名称后连续写入各学号，读到文件末尾 |

例如，下面的代码从项目根目录读取两份二进制样例。请在新建的空表上调用读取函数。

```cpp
StudentListEx students;
AssociationEx club;
std::ifstream roster("data/studentlist/test.dat", std::ios::binary);
std::ifstream members("data/association/test.dat", std::ios::binary);
if (roster && members) {
    students.read_b(roster);
    club.read_b(members, students);
    club.show();
}
```

写入时，用 `std::ofstream` 配合 `std::ios::binary` 分别打开两个输出文件，再调用 `students.write_b(outStudents)` 和 `club.write_b(outClub)`。二进制格式依赖平台的数值表示和字节序，跨平台交换数据时建议优先使用文本格式。

