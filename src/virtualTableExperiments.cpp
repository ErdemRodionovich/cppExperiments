#include <iostream>
#include <memory>

class A
{
public:
  A()
  {
    std::cout << "A()" << std::endl;
    work();
  }

  virtual ~A() { std::cout << "A::~A()" << std::endl; }

  virtual void work() { std::cout << "A::work()" << std::endl; }

  void f() { std::cout << "A::f()" << std::endl; }

  virtual void g(bool h = false)
  {
    std::cout << "A::g()"
              << " h=" << h << std::endl;
  }
};

class B : public A
{
public:
  B()
  {
    std::cout << "B()" << std::endl;
    work();
  }

  ~B() { std::cout << "B:~B()" << std::endl; }

  void work() { std::cout << "B::work()" << std::endl; }

  void f(bool g = false)
  {
    std::cout << "B::f()" << std::endl;
    (void)g;
  }

  void g(bool h, int y = 0)
  {
    std::cout << "B::g() on " << __LINE__ << std::endl;
    (void)h;
    (void)y;
  }

  void g(bool h = true)
  {
    std::cout << "B::g() on " << __LINE__ << " h=" << h << std::endl;
  }
};

class BaseGeoItem
{
public:
  BaseGeoItem()
  {
    log();
  }
  virtual ~BaseGeoItem() = default;

  virtual void log() { std::cout << "BaseGeoItem\n"; }
};

class RoadSegment : public BaseGeoItem
{
public:
  RoadSegment()
  {
    log();
  }
  void log() override { std::cout << "RoadSegment\n"; }
};

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv)
{
  {
    std::cout << __LINE__ << ": ";
    A a;
    std::cout << __LINE__ << ": ";
    a.f();
    std::cout << __LINE__ << ": ";
    a.g();
    std::cout << __LINE__ << ": ";
  }
  std::cout << __LINE__ << ": ";
  {
    std::cout << __LINE__ << ": ";
    std::unique_ptr<A> b(new B());
    std::cout << __LINE__ << ": ";
    b->f();
    std::cout << __LINE__ << ": ";
    b->g();
    std::cout << __LINE__ << ": ";
  }
  std::cout << __LINE__ << ": ";
  {
    std::cout << __LINE__ << ": ";
    B bo;
    std::cout << __LINE__ << ": ";
    bo.f();
    std::cout << __LINE__ << ": ";
    bo.g();
    std::cout << __LINE__ << ": ";
  }
  std::cout << __LINE__ << ": ";
  {
    RoadSegment rs;
    std::cout << __LINE__ << ": ";
  }
  std::cout << __LINE__ << ": ";
}
