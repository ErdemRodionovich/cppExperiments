#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include <iterator>

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv)
{
  std::vector<int> d{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  auto print = [](const auto &cont)
  {
    std::copy(std::begin(cont), std::end(cont),
              std::ostream_iterator<int>{std::cout, ", "});
    std::cout << std::endl;
  };
  std::cout << "Tests with copy algorithms:" << std::endl;
  print(d);
  std::vector<int> evens;
  std::remove_copy_if(std::begin(d), std::end(d), std::back_inserter(evens),
                      [](int i)
                      { return i % 2 != 0; });
  std::cout << "d after remove copy if:" << std::endl;
  print(d);
  std::cout << "evens:" << std::endl;
  print(evens);
  std::cout << "divided by 4:" << std::endl;
  std::accumulate(std::begin(evens), std::end(evens),
                  std::ostream_iterator<int>{std::cout, ", "},
                  [](auto output, auto i)
                  {
                    if (i % 4 == 0)
                    {
                      *output = i / 4;
                      ++output;
                    }
                    return output;
                  });
  std::cout << std::endl
            << "similar by transform:" << std::endl;
  std::ostream_iterator<int> output{std::cout, ", "};
  std::transform_reduce(
      std::begin(evens), std::end(evens), 0, [](auto, auto)
      { return 0; },
      [&](auto i)
      {
        if (i % 4 == 0)
        {
          *output = i / 4;
          ++output;
        }
        return output;
      });
  return 0;
}
