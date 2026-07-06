#include <exception> // For std::bad_exception
#include <iostream>
#include <cstdlib>

#include <execinfo.h>
#include <signal.h>
#include <unistd.h>

#define BOOST_STACKTRACE_USE_BACKTRACE

#include <boost/stacktrace.hpp>
#include <boost/exception/all.hpp>

typedef boost::error_info<struct tag_stacktrace, boost::stacktrace::stacktrace> traced;

using namespace std;

// Exception classes:
class A : public std::exception
{
};
class B : public std::exception
{
};

template <class E>
void throw_with_trace(const E &e)
{
    throw boost::enable_error_info(e)
        << traced(boost::stacktrace::stacktrace());
}

void printStacktrace()
{
    std::cout << boost::stacktrace::stacktrace();
}

void signalHandler(int sig)
{
    std::fprintf(stderr, "Error: signal %d\n", sig);
    printStacktrace();
    std::abort();
}

template <class E>
void tryToPrintBacktrace(const E &error)
{
    const boost::stacktrace::stacktrace *st = boost::get_error_info<traced>(error);
    if (st)
    {
        std::cerr << *st << '\n';
    }
}

void terminateHandler()
{
    std::exception_ptr exptr = std::current_exception();
    if (exptr != 0)
    {
        // the only useful feature of std::exception_ptr is that it can be rethrown...
        try
        {
            std::rethrow_exception(exptr);
        }
        catch (const A &a)
        {
            std::fprintf(stderr, "Terminated due to A\n");
            tryToPrintBacktrace(a);
        }
        catch (const B &b)
        {
            std::fprintf(stderr, "Terminated due to B\n");
            tryToPrintBacktrace(b);
        }
        catch (std::exception &ex)
        {
            std::fprintf(stderr, "Terminated due to exception: %s\n", ex.what());
            tryToPrintBacktrace(ex);
        }
        catch (...)
        {
            std::fprintf(stderr, "Terminated due to unknown exception\n");
        }
    }
    else
    {
        std::fprintf(stderr, "Terminated due to unknown reason :(\n");
    }
    // printStacktrace();
    std::abort();
}

// terminate() handler
void my_thandler()
{
    cout << "terminate called" << endl;
    exit(0);
}

// unexpected() handlers
void my_uhandler1()
{
    std::fprintf(stderr, "Unexpected 1\n");
    throw A();
}
void my_uhandler2() { throw; }

// If we embed this throw statement in f or g,
// the compiler detects the violation and reports
// an error, so we put it in its own function.
void t() { throw_with_trace(B()); }

void f() { throw_with_trace(A()); }
void g() { throw_with_trace(B()); }

int main()
{
    set_terminate(terminateHandler);
    // set_unexpected(my_uhandler1);
    try
    {
        f();
    }
    catch (const A &a)
    {
        cout << "caught an A from f" << endl;
        tryToPrintBacktrace(a);
    }
    // set_unexpected(my_uhandler2);
    try
    {
        g();
    }
    catch (const bad_exception &ex)
    {
        cout << "caught a bad_exception from g" << endl;
        tryToPrintBacktrace(ex);
    }
    try
    {
        f();
    }
    catch (...)
    {
        cout << "This will never print" << endl;
    }
}