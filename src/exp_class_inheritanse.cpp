#include <iostream>
#include <memory>

class A
{
public:
    virtual ~A() noexcept = default;
    virtual void m() = 0;
};

class B : public A
{
public:
    class Err
    {
    };
    ~B()
    {
    }

    void m() override
    {
        std::cout << "B:m" << std::endl;
    }

    friend void check(B &l, B &r)
    {
        l.m();
        r.m();
    }
};

template <typename C, typename T>
void checkType(std::string_view name, std::string_view checkName)
{
    if (std::is_same_v<T, C>)
    {
        std::cout << name << " is " << checkName << std::endl;
    }
    else
    {
        std::cout << name << " is not " << checkName << std::endl;
    }
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv)
{
    B b;
    std::shared_ptr<B> sb = std::make_shared<B>();
    std::cout << "sizeof<shared_ptr<B>()=" << sizeof(sb) << " 3*sizeof(void*)=" << 3 * sizeof(void *) << std::endl;
    B d, f;
    check(d, f);
    char *p, p2;
    checkType<char *, decltype(p)>("p", "char*");
    checkType<char, decltype(p)>("p", "char");
    checkType<char *, decltype(p2)>("p2", "char*");
    checkType<char, decltype(p2)>("p2", "char");
    return 0;
}