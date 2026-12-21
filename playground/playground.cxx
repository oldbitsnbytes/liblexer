#include "playground.h"

#include <lexer/lexer.h>

#include <iostream>
#include <string_view>
#include <vector>

namespace {

enum class token_kind { number, keyword, identifier, op, punctuation };

struct expected_token {
    std::string_view text;
    token_kind kind;
    bool utf_symbol{false};
    bool numeric_metadata{true};
};

struct test_case {
    std::string_view name;
    std::string_view source;
    std::vector<expected_token> expected;
    std::size_t expected_virtual_tokens{0};
    rem::code expected_result{rem::Ready};
};

bool matches_kind(const sl::lang::token_t& token, token_kind kind)
{
    switch (kind) {
        case token_kind::number:      return token.t == sl::lang::type::number_t;
        case token_kind::keyword:     return token.is_keyword();
        case token_kind::identifier:  return token.is_identifier();
        case token_kind::op:          return token.is_operator();
        case token_kind::punctuation: return token.is_punctuation();
    }
    return false;
}

void print_tokens(std::ostream& out, const sl::lang::token_t::list& tokens)
{
    out << "    actual:   ";
    if (tokens.empty()) {
        out << "<no tokens>";
    }
    for (const auto& token : tokens) {
        out << " [" << token.text << " | "
            << sl::lang::component::mnemonic_name(token.m)
            << " | len=" << token.src.length
            << (token.bits.m ? " | virtual" : "") << "]";
    }
    out << '\n';
}

bool run_case(sl::lang::lexer& lexer, const test_case& tc)
{
    sl::lang::token_t::list tokens;
    auto& config = lexer.config();
    config.src = tc.source;
    config.tokens = &tokens;

    auto result = lexer.lcc();
    (void)lexer.debug_dump();

    std::vector<std::string_view> actual_text;
    actual_text.reserve(tokens.size());
    for (const auto& token : tokens) {
        actual_text.push_back(token.text);
    }

    std::vector<std::string> problems;
    if (result != tc.expected_result) {
        problems.push_back("lcc() result mismatch");
    }
    if (actual_text.size() != tc.expected.size()) {
        problems.push_back("token count mismatch");
    } else {
        for (std::size_t i = 0; i < actual_text.size(); ++i) {
            if (actual_text[i] != tc.expected[i].text) {
                problems.push_back("token text mismatch");
                break;
            }
            if (!matches_kind(tokens[i], tc.expected[i].kind)) {
                problems.push_back("token kind mismatch");
                break;
            }
            if (tc.expected[i].kind == token_kind::number
                && tc.expected[i].numeric_metadata
                && !tokens[i].num) {
                problems.push_back("number token has no numeric metadata");
                break;
            }
            if (tc.expected[i].utf_symbol && !tokens[i].bits.u) {
                problems.push_back("expected single UTF-8 symbol flag");
                break;
            }
        }
    }

    std::size_t virtual_tokens = 0;
    for (const auto& token : tokens) {
        if (token.bits.m && token.src.length == 0) {
            ++virtual_tokens;
            if (!static_cast<bool>(token)) {
                problems.push_back("zero-width virtual token is not valid");
            }
        }
    }
    if (virtual_tokens != tc.expected_virtual_tokens) {
        problems.push_back("virtual token count mismatch");
    }

    if (problems.empty()) {
        std::cout << "[ PASS ] " << tc.name << " : `" << tc.source << "`\n";
        return true;
    }

    std::cout << "[ FAIL ] " << tc.name << " : `" << tc.source << "`\n";
    std::cout << "    reason:   " << problems.front() << '\n';
    std::cout << "    expected: ";
    for (const auto& token : tc.expected) {
        std::cout << " [" << token.text << "]";
    }
    std::cout << " (virtual=" << tc.expected_virtual_tokens << ")\n";
    print_tokens(std::cout, tokens);
    return false;
}

} // namespace

rem::code playground::start_log_thread()
{
    m_log.open(std::ios_base::out | std::ios_base::trunc);
    log::info << rem::this_location() << log::eol;
    log::write << "Started logbook thread." << log::eol;
    return rem::Ready;
}

rem::code playground::end_log_thread()
{
    log::info << rem::this_location() << log::eol;
    m_log.stop();
    return rem::Done;
}

rem::code playground::run()
{
    playground play;
    play.start_log_thread();

    using k = token_kind;
    const std::vector<test_case> cases{
        {"integer", "42", {{"42", k::number}}},
        {"real", "42.042", {{"42.042", k::number}}},
        {"hexadecimal", "0x2A", {{"0x2A", k::number}}},
        {"keyword and punctuation", "return;", {{"return", k::keyword}, {";", k::punctuation}}},
        {"keyword and call-like paren", "if(x)", {{"if", k::keyword}, {"(", k::op}, {"x", k::identifier}, {")", k::op}}},
        {"left shift assign", "<<=", {{"<<=", k::op}}},
        {"right shift assign", ">>=", {{">>=", k::op}}},
        {"implicit multiply", "4ac", {{"4", k::number}, {"*", k::op}, {"a", k::identifier}, {"*", k::op}, {"c", k::identifier}}, 2},
        {"separated values are not implicit multiply", "4 ac", {{"4", k::number}, {"ac", k::identifier}}},
        {"identifier at end of buffer", "value", {{"value", k::identifier}}},
        {"radical expression", "c=(a^2 + b^2)^/2;", {
            {"c", k::identifier}, {"=", k::op}, {"(", k::op},
            {"a", k::identifier}, {"^", k::op}, {"2", k::number},
            {"+", k::op},
            {"b", k::identifier}, {"^", k::op}, {"2", k::number},
            {")", k::op}, {"^/", k::op}, {"2", k::number}, {";", k::punctuation},
        }},
        {"square root prefix operator", "c=sqrt(a^2+b^2);", {
            {"c", k::identifier}, {"=", k::op}, {"sqrt", k::op}, {"(", k::op},
            {"a", k::identifier}, {"^", k::op}, {"2", k::number},
            {"+", k::op},
            {"b", k::identifier}, {"^", k::op}, {"2", k::number},
            {")", k::op}, {";", k::punctuation},
        }},
        {"square root unicode prefix operator", "c=√(a^2+b^2);", {
            {"c", k::identifier}, {"=", k::op}, {"√", k::op, true}, {"(", k::op},
            {"a", k::identifier}, {"^", k::op}, {"2", k::number},
            {"+", k::op},
            {"b", k::identifier}, {"^", k::op}, {"2", k::number},
            {")", k::op}, {";", k::punctuation},
        }},
        {"unicode pi number", "π", {{"π", k::number, true, false}}},
        {"line comment skipped", "a // commentaire\nb", {
            {"a", k::identifier}, {"b", k::identifier},
        }},
        {"line comment at end of buffer", "value // trailing", {
            {"value", k::identifier},
        }},
        {"block comment skipped", "a /* commentaire */ b", {
            {"a", k::identifier}, {"b", k::identifier},
        }},
        {"block comment with newline", "a /* ligne 1\nligne 2 */ b", {
            {"a", k::identifier}, {"b", k::identifier},
        }},
        {"block opener inside line comment", "a // /* not a block\nb", {
            {"a", k::identifier}, {"b", k::identifier},
        }},
        {"line opener inside block comment", "a /* // not a line */ b", {
            {"a", k::identifier}, {"b", k::identifier},
        }},
        {"comment-only source produces no tokens", "// only comment", {}},
        {"unterminated block comment fails", "a /* nope", {
            {"a", k::identifier},
        }, 0, rem::Failed},
    };

    sl::lang::token_table table;
    table.assign();

    sl::lang::lexer lexer;
    lexer.config().table = &table;

    std::size_t passed = 0;
    for (const auto& tc : cases) {
        if (run_case(lexer, tc)) {
            ++passed;
        }
    }

    std::cout << "\n" << passed << '/' << cases.size() << " cases passed.\n";

    play.end_log_thread();
    return passed == cases.size() ? rem::Success : rem::Failed;
}
