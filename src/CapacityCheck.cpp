#include <iostream>
#include <vector>
#include <unordered_map>

template <typename C, typename F>
std::size_t runCheck(C &container, std::size_t capacity, F modifier, std::string_view name)
{
    std::cout << "Capacity: " << capacity << " start check on " << name << "\n";
    for (int i = 0; i < 10000; ++i)
    {
        modifier(i);
        if (capacity != container.capacity())
        {
            std::cout << ((capacity < container.capacity()) ? "increased" : "decreased") << ": " << container.capacity() << " size: " << container.size() << " on " << name << "\n";
            capacity = container.capacity();
        }
    }
    return capacity;
}

int main(int argc, char **argv)
{
    std::vector<int> v;
    std::size_t capacity{v.capacity()};
    capacity = runCheck(v, capacity, [&v](int i)
                        { v.push_back(1); }, "push_back");
    capacity = runCheck(v, capacity, [&v](int [[maybe_unused]] i)
                        { v.pop_back(); }, "pop_back");
    std::cout << "Check finished, capacity: " << capacity << " size: " << v.size() << "\n";
}