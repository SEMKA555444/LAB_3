#pragma once

#include <chrono>
#include <cmath>
#include <cstddef>
#include <exception>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace testfw {

struct AssertionFailure : public runtime_error {
    explicit AssertionFailure(const string& msg) : runtime_error(msg) {}
};

struct TestCase {
    string suite;
    string name;
    function<void()> fn;
};

class TestRegistry {
private:
    vector<TestCase> cases_;
    size_t assertions_ = 0;

    TestRegistry() = default;

public:
    static TestRegistry& instance() {
        static TestRegistry reg;
        return reg;
    }

    void add(string suite, string name, function<void()> fn) {
        cases_.push_back(TestCase{move(suite), move(name), move(fn)});
    }

    void recordAssertion() noexcept {
        ++assertions_;
    }

    int runAll() {
        assertions_ = 0;
        size_t passed = 0;
        size_t failed = 0;

        cout << "============================================================\n";
        cout << " Запуск модульных тестов (C++ Unit Test Suite)\n";
        cout << "============================================================\n";

        const auto suiteStart = chrono::steady_clock::now();
        for (const auto& tc : cases_) {
            try {
                tc.fn();
                ++passed;
                cout << "  [PASS] " << tc.suite << "::" << tc.name << '\n';
            } catch (const exception& ex) {
                ++failed;
                cout << "  [FAIL] " << tc.suite << "::" << tc.name
                     << " -> " << ex.what() << '\n';
            } catch (...) {
                ++failed;
                cout << "  [FAIL] " << tc.suite << "::" << tc.name
                     << " -> unknown exception\n";
            }
        }
        const auto suiteEnd = chrono::steady_clock::now();
        const double totalMs =
            chrono::duration<double, milli>(suiteEnd - suiteStart).count();

        cout << "------------------------------------------------------------\n";
        cout << " Итого: " << passed << " пройдено, " << failed << " провалено"
             << " | Проверок (assertions): " << assertions_
             << " | Время: " << fixed << setprecision(2) << totalMs << " мс\n";
        cout << "============================================================\n";
        return failed == 0 ? 0 : 1;
    }
};

struct AutoRegistrar {
    AutoRegistrar(const char* suite, const char* name, void (*fn)()) {
        TestRegistry::instance().add(suite, name, fn);
    }
};

inline void requireTrue(bool cond, const char* expr, const char* file, int line) {
    TestRegistry::instance().recordAssertion();
    if (!cond) {
        ostringstream oss;
        oss << file << ':' << line << ": REQUIRE(" << expr << ") failed";
        throw AssertionFailure(oss.str());
    }
}

template <typename A, typename B>
inline void requireEq(const A& a, const B& b, const char* exprA, const char* exprB, const char* file, int line) {
    TestRegistry::instance().recordAssertion();
    if (!(a == b)) {
        ostringstream oss;
        oss << file << ':' << line << ": REQUIRE_EQ(" << exprA << ", " << exprB << ") failed";
        throw AssertionFailure(oss.str());
    }
}

inline void requireNear(double a, double b, double eps, const char* exprA, const char* exprB, const char* file, int line) {
    TestRegistry::instance().recordAssertion();
    if (fabs(a - b) > eps) {
        ostringstream oss;
        oss << file << ':' << line << ": REQUIRE_NEAR(" << exprA << ", " << exprB
            << ") failed (" << a << " vs " << b << ')';
        throw AssertionFailure(oss.str());
    }
}

} // namespace testfw

#define TESTFW_CONCAT_INNER(a, b) a##b
#define TESTFW_CONCAT(a, b) TESTFW_CONCAT_INNER(a, b)

#define TEST_CASE(suite, name) \
    static void TESTFW_CONCAT(test_fn_, __LINE__)(); \
    static ::testfw::AutoRegistrar TESTFW_CONCAT(test_reg_, __LINE__)( \
        suite, name, &TESTFW_CONCAT(test_fn_, __LINE__)); \
    static void TESTFW_CONCAT(test_fn_, __LINE__)()

#define REQUIRE(expr) ::testfw::requireTrue(static_cast<bool>(expr), #expr, __FILE__, __LINE__)
#define REQUIRE_EQ(a, b) ::testfw::requireEq((a), (b), #a, #b, __FILE__, __LINE__)
#define REQUIRE_NEAR(a, b, eps) ::testfw::requireNear((a), (b), (eps), #a, #b, __FILE__, __LINE__)
#define REQUIRE_THROWS(stmt)                                                  \
    do {                                                                      \
        ::testfw::TestRegistry::instance().recordAssertion();                 \
        bool caughtException = false;                                         \
        try {                                                                 \
            stmt;                                                             \
        } catch (...) {                                                       \
            caughtException = true;                                           \
        }                                                                     \
        if (!caughtException) {                                               \
            ostringstream oss;                                                \
            oss << __FILE__ << ':' << __LINE__ << ": REQUIRE_THROWS failed";  \
            throw ::testfw::AssertionFailure(oss.str());                      \
        }                                                                     \
    } while (false)
