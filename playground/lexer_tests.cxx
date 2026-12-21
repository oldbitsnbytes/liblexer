#include "playground.h"

#include <lexer/lexer.h>

#include <cstddef>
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

struct lexer_case {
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

struct lexer_fixture {
    sl::lang::token_table table;
    sl::lang::lexer lexer;

    lexer_fixture()
    {
        table.assign();
        lexer.config().table = &table;
    }
};

lexer_fixture& fixture()
{
    static lexer_fixture instance;
    return instance;
}

rem::code run_lexer_case(const lexer_case& tc)
{
    sl::lang::token_t::list tokens;
    auto& config = fixture().lexer.config();
    config.src = tc.source;
    config.tokens = &tokens;

    const auto result = fixture().lexer.lcc();
    (void)fixture().lexer.debug_dump();

    playground::check::equal(result, tc.expected_result);

    if (playground::check::equal(tokens.size(), tc.expected.size())) {
        for (std::size_t i = 0; i < tokens.size(); ++i) {
            const auto& token = tokens[i];
            const auto& expected = tc.expected[i];

            playground::check::equal(token.text, expected.text);
            playground::check::is_true(matches_kind(token, expected.kind));

            if (expected.kind == token_kind::number && expected.numeric_metadata) {
                playground::check::is_true(!!token.num);
            }
            if (expected.utf_symbol) {
                playground::check::is_true(!!token.bits.u);
            }
        }
    }

    std::size_t virtual_tokens = 0;
    for (const auto& token : tokens) {
        if (token.bits.m && token.src.length == 0) {
            ++virtual_tokens;
            playground::check::is_true(!!token);
        }
    }
    playground::check::equal(virtual_tokens, tc.expected_virtual_tokens);

    return rem::Success;
}

using k = token_kind;

const std::vector<lexer_case> lexer_cases{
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

std::vector<playground::test_case> make_lexer_cases()
{
    std::vector<playground::test_case> result;
    result.reserve(lexer_cases.size());
    for (const auto& tc : lexer_cases) {
        result.push_back({tc.name, [&tc]() { return run_lexer_case(tc); }});
    }
    return result;
}

const playground::suite lexer_suite{"lexer", make_lexer_cases()};

} // namespace
