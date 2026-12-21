#include "playground.h"

#include <sl/log.h>

#include <exception>
#include <iostream>
#include <utility>

namespace playground {

namespace {

struct registry {
    std::vector<const suite*> suites;

    static registry& instance()
    {
        static registry r;
        return r;
    }

    void add(const suite* s)
    {
        suites.push_back(s);
    }
};

struct test_state {
    std::vector<std::string> failures;
};

thread_local test_state* active_state = nullptr;

} // namespace

suite::suite(std::string_view name_, std::vector<test_case> cases_)
    : name(name_), cases(std::move(cases_))
{
    registry::instance().add(this);
}

namespace detail {

void report_failure(std::string_view message, std::source_location location)
{
    sl::string text;
    text << rem::strip_filename(location.file_name())
         << ':' << location.line() << ": " << message;

    if (active_state) {
        active_state->failures.emplace_back(*text);
    }
    log::error << *text << log::eol;
}

} // namespace detail

rem::code run()
{
    log book{"playground_logs"};
    book.open(std::ios_base::out | std::ios_base::trunc);
    log::info << rem::this_location() << log::eol;
    log::write << "Started playground test session." << log::eol;

    std::size_t passed = 0;
    std::size_t failed = 0;

    for (const suite* current_suite : registry::instance().suites) {
        for (const auto& current_case : current_suite->cases) {
            test_state state;
            active_state = &state;

            sl::string title;
            title << current_suite->name << " :: " << current_case.name;

            log::write << "test: " << *title << log::eol;

            rem::code result = rem::Success;
            {
                auto scope = log::enter(std::string(*title));
                try {
                    if (current_case.function) {
                        result = current_case.function();
                    }
                    else {
                        check::fail("test case has no function");
                        result = rem::Failed;
                    }
                }
                catch (const std::exception& e) {
                    sl::string message;
                    message << "unhandled exception: " << e.what();
                    check::fail(*message);
                    result = rem::Failed;
                }
                catch (...) {
                    check::fail("unhandled unknown exception");
                    result = rem::Failed;
                }
            }

            active_state = nullptr;

            const bool ok = !!result && state.failures.empty();
            sl::string line;
            if (ok) {
                ++passed;
                line << color::Lime << "[ PASS ] " << color::R << *title;
            }
            else {
                ++failed;
                line << color::Red << "[ FAIL ] " << color::R << *title;
            }
            std::cout << *line << '\n';
            for (const auto& failure : state.failures) {
                std::cout << "    " << failure << '\n';
            }
        }
    }

    sl::string summary;
    summary << "\n" << passed << '/' << (passed + failed) << " tests passed.";
    std::cout << *summary << '\n';
    log::write << *summary << log::eol;
    log::info << rem::Done << log::eol;

    book.stop();
    return failed == 0 ? rem::Success : rem::Failed;
}

} // namespace playground
