#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <tuple>
#include <vector>

#include "configure.h"

class A
{
public:
  A() {}
  A(int) {}
  A(const A &) { ++copies; }
  A(A &&) { ++moves; }
  A &operator=(const A &)
  {
    ++assignes;
    return *this;
  }
  ~A() {}

  static int copies;
  static int moves;
  static int assignes;
};

int A::copies = 0;
int A::moves = 0;
int A::assignes = 0;

#define printResult()                                                        \
  std::cout << __LINE__ << ": copies=" << A::copies << " moves=" << A::moves \
            << " assignes=" << A::assignes << std::endl;                     \
  A::copies = 0;                                                             \
  A::moves = 0;                                                              \
  A::assignes = 0;

void vectors()
{
  printResult();
  std::vector<A> a;
  a.reserve(100);
  a.emplace_back(A());
  printResult();
  a.emplace_back();
  printResult();
  a.push_back(A());
  printResult();
  A b;
  a.push_back(b);
  printResult();
  a.push_back(1);
  printResult();
  a.emplace_back(2);
  printResult();
}

void maps()
{
  printResult();
  std::map<int, A> ma;
  ma[0] = A();
  printResult();
  ma.insert({1, A()});
  printResult();
  ma.try_emplace(2, 9);
  printResult();
  ma.emplace(3, A(5));
  printResult();
  ma.emplace(4, 2);
  printResult();
  ma.try_emplace(2, A());
  printResult();
  ma.try_emplace(5, A());
  printResult();
  A d;
  ma.try_emplace(6, std::move(d));
  printResult();
  auto five = ma.extract(5);
  printResult();
  auto six = ma.extract(6);
  printResult();
  std::swap(five.key(), six.key());
  printResult();
  ma.insert(std::move(five));
  printResult();
  ma.insert(std::move(six));
  printResult();
}

void lambdas()
{
  printResult();
  A c;
  auto l = [&c]()
  { (void)c; };
  l();
  printResult();
  auto lv = [c]()
  { (void)c; };
  lv();
  printResult();
  auto cp = [](const A &s)
  { return s; };
  auto f = cp(c);
  printResult();
  auto cr = [](const A &s) -> const A &
  { return s; };
  auto rf = cr(c);
  printResult();
  const A &crf = cr(c);
  (void)crf;
  printResult();
  auto par = [](A p)
  {
    printResult();
    return p;
  };
  auto pc = par(c);
  printResult();
  auto nc = []()
  { return A(); };
  auto ncr = nc();
  printResult();
  auto rvo = []()
  {
    A h;
    (void)h;
    return h;
  };
  auto orv = rvo();
  printResult();
  auto rvo2 = [](bool s)
  {
    A g;
    A j;
    if (s)
    {
      return g;
    }
    else
    {
      return j;
    }
  };
  auto orv2 = rvo2(true);
  printResult();
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv)
{
  std::cout << "Hello world! MajorVersion=" << ertb::VERSION_MAJOR
            << " Minor=" << ertb::VERSION_MINOR << std::endl;
  vectors();
  maps();
  lambdas();

  return 0;
}
