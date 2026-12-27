#include "playground.h"

#include <lexer/lexer.h>
#include <lexer/lexical_colors.h>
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

        sl::string colored;
        for (const auto& token : tokens) {
            colored << sl::lang::lexical_color_db::paint(token);
        }
        log::write << "Lexical coloring:" << log::eol;
        log::write << *colored << log::eol;

        check::equal(result, rem::Ready);
        check::equal(dumped, rem::Ready);
        check::equal(tokens.size(), std::size_t{14});
        check::is_true((tokens[1].s & sl::lang::type::assign_t) != 0);
        check::equal(sl::lang::lexical_color_db::fg_for(tokens[1]), color::HotPink);
        return result == rem::Ready && tokens.size() == std::size_t{14}
                   ? rem::Success
                   : rem::Failed;
    }},
    {"lexical color db maps token types", [] {
        const auto make_token = [](sl::lang::type::value t, sl::lang::type::value s,
                                   sl::lang::mnemonic m = sl::lang::mnemonic::noop) {
            sl::lang::token_t token{};
            token.t = t;
            token.s = s;
            token.m = m;
            return token;
        };

        const auto comment = make_token(sl::lang::type::punctuation_t,
                                        sl::lang::type::punctuation_t,
                                        sl::lang::mnemonic::kw_line_comment);
        const auto number = make_token(sl::lang::type::number_t, sl::lang::type::number_t);
        const auto text = make_token(sl::lang::type::text_t, sl::lang::type::text_t);
        const auto type = make_token(sl::lang::type::prefix_t,
                                     sl::lang::type::prefix_t | sl::lang::type::operator_t
                                         | sl::lang::type::u8_t | sl::lang::type::type_t
                                         | sl::lang::type::keyword_t);
        const auto keyword = make_token(sl::lang::type::keyword_t, sl::lang::type::keyword_t);
        const auto identifier = make_token(sl::lang::type::id_t,
                                           sl::lang::type::id_t | sl::lang::type::leaf_t);
        const auto open_pair = make_token(sl::lang::type::openpair_t,
                                          sl::lang::type::binary_t | sl::lang::type::operator_t
                                              | sl::lang::type::openpair_t);
        const auto punctuation = make_token(sl::lang::type::punctuation_t,
                                            sl::lang::type::punctuation_t);
        const auto assignment = make_token(sl::lang::type::binary_t,
                                           sl::lang::type::binary_t | sl::lang::type::operator_t
                                               | sl::lang::type::assign_t);
        const auto op = make_token(sl::lang::type::binary_t,
                                   sl::lang::type::binary_t | sl::lang::type::operator_t);

        bool ok = true;
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(comment), color::Grey54);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(number), color::Orange1);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(text), color::LightSalmon1);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(type), color::SpringGreen2);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(keyword), color::SteelBlue1);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(identifier), color::White);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(open_pair), color::Yellow2);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(punctuation), color::Grey70);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(assignment), color::HotPink);
        ok &= check::equal(sl::lang::lexical_color_db::fg_for(op), color::OrangeRed1);
        return ok ? rem::Success : rem::Failed;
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
