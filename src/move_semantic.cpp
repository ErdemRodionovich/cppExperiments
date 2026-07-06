#include <iostream>
#include <utility> // Required for std::move

class DynamicBuffer
{
private:
    size_t m_size;
    int *m_data;

public:
    // 1. Standard Constructor
    explicit DynamicBuffer(size_t size) : m_size(size), m_data(new int[size])
    {
        std::cout << "[Constructor] Allocated " << m_size << " integers.\n";
    }

    // 2. Destructor
    ~DynamicBuffer()
    {
        if (m_data != nullptr)
        {
            std::cout << "[Destructor] Freeing " << m_size << " integers.\n";
            delete[] m_data;
        }
        else
        {
            std::cout << "[Destructor] Nothing to free (Hollow/Moved-from state).\n";
        }
    }

    // 3. Copy Constructor (Deep Copy)
    // Invoked when copying an lvalue (an object with a name)
    DynamicBuffer(const DynamicBuffer &other) : m_size(other.m_size), m_data(new int[other.m_size])
    {
        std::cout << "[Copy Constructor] Deep copying " << m_size << " integers.\n";
        for (size_t i = 0; i < m_size; ++i)
        {
            m_data[i] = other.m_data[i];
        }
    }

    // 4. Move Constructor (Shallow Copy + Resource Theft)
    // Invoked when copying an rvalue (temporary object or std::move)
    // noexcept is crucial! It tells containers like std::vector it's safe to use.
    DynamicBuffer(DynamicBuffer &&other) noexcept : m_size(other.m_size), m_data(other.m_data)
    {
        std::cout << "[Move Constructor] Stealing " << m_size << " integers.\n";

        // Strip the source object of its pointers so it doesn't delete our stolen data!
        other.m_data = nullptr;
        other.m_size = 0;
    }

    // 5. Copy Assignment Operator
    DynamicBuffer &operator=(const DynamicBuffer &other)
    {
        std::cout << "[Copy Assignment] Deep copying via assignment.\n";
        if (this == &other)
            return *this;

        delete[] m_data; // Clean up our existing resource

        m_size = other.m_size;
        m_data = new int[m_size];
        for (size_t i = 0; i < m_size; ++i)
        {
            m_data[i] = other.m_data[i];
        }
        return *this;
    }

    // 6. Move Assignment Operator
    DynamicBuffer &operator=(DynamicBuffer &&other) noexcept
    {
        std::cout << "[Move Assignment] Stealing via assignment.\n";
        if (this == &other)
            return *this;

        delete[] m_data; // Clean up our existing resource

        // Steal the brain
        m_data = other.m_data;
        m_size = other.m_size;

        // Reset the victim
        other.m_data = nullptr;
        other.m_size = 0;

        return *this;
    }

    std::size_t size() const noexcept
    {
        return m_size;
    }
};

void byValue(DynamicBuffer b)
{
    std::cout << "\n byValue: " << b.size() << "\n";
}

void byRef(const DynamicBuffer &r)
{
    std::cout << "\n byRef: " << r.size() << "\n";
}

void byRValue(DynamicBuffer &&rv)
{
    std::cout << "\n byRValue: " << rv.size() << "\n";
}

template <typename T>
void byTemplate(T &&t)
{
    std::cout << "\n byTemplate: " << t.size() << "\n";
}

template <typename T>
void byTemplateSecond(T &&t)
{
    std::cout << "\n byTemplateSecond: " << t.size() << "\nforward:\n";
    byTemplate(std::forward<T &&>(t));
}

// A helper function that returns a temporary object (Rvalue)
DynamicBuffer createBuffer()
{
    DynamicBuffer temp(50);
    return temp;
}

int main()
{
    std::cout << "--- Scenario 1: Traditional Copying (Lvalue) ---\n";
    DynamicBuffer buf1(100);
    DynamicBuffer buf2 = buf1; // Triggers Copy Constructor

    std::cout << "\n--- Scenario 2: Moving a Temporary (Rvalue) ---\n";
    // createBuffer() returns a temporary. Instead of copying it, we steal it.
    DynamicBuffer buf3 = createBuffer(); // Triggers Move Constructor

    std::cout << "\n--- Scenario 3: Explicitly Forcing a Move with std::move ---\n";
    // buf1 is an lvalue, but we promise we don't need it anymore.
    // std::move cast it to an rvalue reference (DynamicBuffer&&)
    DynamicBuffer buf4 = std::move(buf1); // Triggers Move Constructor

    std::cout << "\n--- Scenario 4: Assignments ---\n";
    DynamicBuffer buf5(10);
    buf5 = buf2;            // Triggers Copy Assignment
    buf5 = std::move(buf4); // Triggers Move Assignment

    std::cout << "\n--- Scenario 5: By value ---\n";
    byValue(buf5);

    std::cout << "\n--- Scenario 6: By reference ---\n";
    byRef(buf5);

    std::cout << "\n--- Scenario 7: By RValue ---\n";
    byRValue(std::move(buf5));

    std::cout << "\n--- Scenario 8: By template (ref) ---\n";
    byTemplate(buf3);

    std::cout << "\n--- Scenario 9: By template (move) ---\n";
    byTemplate(std::move(buf3));

    std::cout << "\n--- Scenario 10: By template with forward (ref) ---\n";
    byTemplateSecond(buf2);

    std::cout << "\n--- Scenario 10: By template with forward (move) ---\n";
    byTemplateSecond(std::move(buf2));

    std::cout << "\n--- Exiting Main (Destructors will fire) ---\n";
    return 0;
}