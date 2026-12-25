#include "test.hpp"

static TestCase* g_tests = NULL;
static int g_failures = 0;

TestCase::TestCase(const char* name, void (*run)()) :
    name(name), run(run), next(g_tests)
{
    g_tests = this;
}

void test_failure(const char* file, int line, const std::string& what)
{
    std::cout << "    " << file << ":" << line << ": " << what << std::endl;
    ++g_failures;
}

int main()
{
    int total = 0;
    int failed = 0;

    for (TestCase* test = g_tests; test != NULL; test = test->next)
    {
        int before = g_failures;
        try
        {
            test->run();
        }
        catch (const std::exception& e)
        {
            test_failure(test->name, 0, std::string("exception: ") + e.what());
        }
        if (g_failures != before)
        {
            std::cout << "FAIL " << test->name << std::endl;
            ++failed;
        }
        ++total;
    }
    std::cout << total - failed << "/" << total << " unit tests passed" << std::endl;
    return failed ? 1 : 0;
}
