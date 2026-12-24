#include "playground.h"

#include <lexer/lexer.h>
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

namespace {

const suite lexer_suite{"lexer", {
    {"lex a = 42; b = (4ac);", [] {
        sl::lang::token_table table;
        table.assign();

        sl::lang::token_t::list tokens;
        sl::lang::lexer lexer;
        lexer.config().table = &table;
        lexer.config().tokens = &tokens;
        lexer.config().src = "a = 42; b = (4ac);";

        const auto result = lexer.lcc();
        const auto dumped = lexer.debug_dump();

        check::equal(result, rem::Ready);
        check::equal(dumped, rem::Ready);
        check::equal(tokens.size(), std::size_t{14});
        return result == rem::Ready && tokens.size() == std::size_t{14}
                   ? rem::Success
                   : rem::Failed;
    }},
}};

} // namespace

rem::code run()
{
    class log book{"playground_logs"};

    book.open(std::ios_base::out | std::ios_base::trunc);
    auto _ = log::enter("Started playground test session.");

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
    summary << passed << '/' << (passed + failed) << " tests passed.";
    // std::cout << *summary << '\n';
    log::write << *summary << log::eol;
    log::info << rem::Done << log::eol;

    book.stop();
    return failed == 0 ? rem::Success : rem::Failed;
}

} // namespace playground
