#ifndef _MYSTRING
#define _MYSTRING
#include <fstream>

class Mystring {
public:
    Mystring() : Mystring(nullptr) {}
    Mystring(const char *p);
    Mystring(const Mystring &s);
    Mystring(Mystring &&s) noexcept;
    ~Mystring() { delete[] _start; }

    Mystring &operator =(const Mystring &x);
    Mystring &operator =(Mystring &&x) noexcept;
    bool operator ==(const Mystring &x) const;
    explicit operator const char *() const { return _start; }

    friend std::ostream &operator <<(std::ostream &out, const Mystring &x);
    friend std::ofstream &operator <<(std::ofstream &out, const Mystring &x);
    friend std::ifstream &operator >>(std::ifstream &in, Mystring &x);
    std::ofstream &write_b(std::ofstream &out) const ;
    std::ifstream &read_b(std::ifstream &in);

    Mystring &set_string(const char *p = nullptr);
    Mystring &append(const char *p);
    Mystring &append(Mystring &s) {
        append(s._start);
        return *this;
    }

    int get_length() const { return _len; }
    const char *get_string() const { return _start; }

private:
    char *_start;
    int _len;
};

inline bool Mystring::operator==(const Mystring &x) const {
    if (_len != x._len)
        return 0;
    else {
        for (int i = 0; i < _len; i++)
            if (_start[i] != x._start[i])
                return 0;
        return 1;
    }
}

#endif
