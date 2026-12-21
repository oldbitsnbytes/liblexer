#pragma once

#include <functional>
#include <source_location>
#include <string>
#include <string_view>
#include <vector>

#include <sl/rem.h>
#include <sl/string.h>

namespace playground {

using test_function = std::function<rem::code()>;

struct test_case {
    std::string_view name;
    test_function function;
};

struct suite {
    std::string_view name;
    std::vector<test_case> cases;
    suite(std::string_view name_, std::vector<test_case> cases_);
};

namespace detail {
void report_failure(std::string_view message, std::source_location location);
}

namespace check {

template <typename Actual, typename Expected>
bool equal(const Actual& actual, const Expected& expected,
           std::source_location location = std::source_location::current())
{
    if (actual == expected) return true;
    sl::string message;
    message << "expected <" << expected << ">, got <" << actual << ">";
    detail::report_failure(*message, location);
    return false;
}

template <typename Actual, typename Expected>
bool not_equal(const Actual& actual, const Expected& expected,
               std::source_location location = std::source_location::current())
{
    if (!(actual == expected)) return true;
    sl::string message;
    message << "expected something different from <" << actual << ">";
    detail::report_failure(*message, location);
    return false;
}

inline bool is_true(bool condition,
                    std::source_location location = std::source_location::current())
{
    if (condition) return true;
    detail::report_failure("expected condition to be true", location);
    return false;
}

inline bool is_false(bool condition,
                     std::source_location location = std::source_location::current())
{
    if (!condition) return true;
    detail::report_failure("expected condition to be false", location);
    return false;
}

inline void fail(std::string_view message,
                 std::source_location location = std::source_location::current())
{
    detail::report_failure(message, location);
}

} // namespace check

rem::code run();

} // namespace playground
