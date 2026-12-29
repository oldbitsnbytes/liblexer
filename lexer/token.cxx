//
// Created by Serge Lussier on 2026-10-03.
//

#include <lexer/token.h>
#include <sl/log.h>

#include <cctype>

namespace sl::lang {
std::string token_t::mark()
{
    std::string_view line;
    sl::string      mtext;
    auto orig = src.begin - src.offset;

    auto cc = src.begin;
    // debug de a ligne:
    while ((cc >  orig) && (*cc != '\n') && (*cc != '\r')) --cc;
    if (*cc =='\n' || *cc =='\r') cc++;
    auto line_start = cc;
    cc = src.begin;
    // fin de la ligne :
    while ((cc < src.end) && (*cc != '\n') && (*cc != '\r')) ++cc;
    if (*cc =='\n' || *cc =='\r') --cc;
    line = {line_start, static_cast<size_t>(cc-line_start)};
    int len = static_cast<int>(src.begin-line_start);
    if (len < 0) return "";
    mtext << line.data();// << '\n';
    if (len>0)
        mtext << sl::string::fill(' ', len);
    mtext << '^';
    return *mtext;
}

token_table::token_table()
{
}

token_table::token_table(const token_table& other)
    : tokens_reference_table(
          other.tokens_reference_table
              ? std::make_unique<token_t::list>(*other.tokens_reference_table)
              : nullptr)
{
}

token_table& token_table::operator=(const token_table& other)
{
    if (this == &other) return *this;
    tokens_reference_table =
        other.tokens_reference_table
            ? std::make_unique<token_t::list>(*other.tokens_reference_table)
            : nullptr;
    return *this;
}

token_table::~token_table() = default;

rem::code token_table::assign()
{
    log::info << rem::this_location() << log::eol;
    log::write << " Assign default tokens reference table in heap:" << log::eol;
    tokens_reference_table = std::make_unique<token_t::list>();
    *tokens_reference_table = {
#include <lexer/default_tokens_table.h>
 
    };
    log::write << "Tokens reference table has " << color::Yellow << (int)tokens_reference_table->size() << color::Reset << " entries." << log::eol;
    log::write << rem::Done << log::eol;
    return rem::Done;
}

token_t token_table::scan(lang::scanner& _scan)
{
    _scan.skip_ws();
    if (_scan.eof()) return {};
    if (!tokens_reference_table) {
        log::error << rem::this_location() << log::eol;
        log::write << "token reference table is null; call assign() first." << log::eol;
        return {};
    }

    const auto [R, N] = _scan.scan_num_expr();
    if (R == rem::Ready) {
        token_t token;
        token.t = type::number_t;
        token.s = type::number_t | type::const_t | N.value_type | type::leaf_t;
        token.m = mnemonic::noop;
        token.text = N.segment;
        token.src = _scan.location_data;
        token.src.begin = _scan.cursor;
        token.src.length = token.text.size();
        token.src.end = _scan.cursor + token.text.size();
        token.bits.v = 1;
        token.num = std::make_shared<scanner::numbers>(N);
        token.name = component::mnemonic_name(mnemonic::op_operand);
        return token;
    }
    if (R != rem::Rejected) {
        log::error << rem::this_location() << log::eol;
        log::write << "numeric literal scan failed: " << R << log::eol;
        return {};
    }

    if (auto [R, symbol] = _scan.scan_utf8_symbol(); !!R) {
        // A single UTF-8 symbol is matched as-is against the token texts
        // (e.g. "√", "π"), and automatically flagged as a single symbol.
        for (const auto& entry : *tokens_reference_table) {
            if (entry.text != symbol) continue;
            token_t token = entry;
            token.src = _scan.location_data;
            token.src.begin = _scan.cursor;
            token.src.length = symbol.size();
            token.src.end = _scan.cursor + symbol.size();
            token.text = symbol;
            token.bits.u = 1;
            return token;
        }
        return {};
    }

    const std::string_view input(
        _scan.cursor,
        static_cast<std::size_t>(_scan.end - _scan.cursor)
    );

    const auto is_word_char = [](char ch) {
        const auto c = static_cast<unsigned char>(ch);
        return std::isalnum(c) || ch == '_';
    };

    const token_t* best_match = nullptr;
    std::size_t best_length = 0;

    for (const auto& token : *tokens_reference_table) {
        if (token.text.empty() || token.text.size() > input.size()) continue;
        if (!input.starts_with(token.text)) continue;

        // Word-like tokens (keywords, types, named operators) must not match
        // inside a longer identifier: `if(x)` matches, `ifx` does not.
        if (is_word_char(token.text.back())
            && token.text.size() < input.size()
            && is_word_char(input[token.text.size()])) {
            continue;
        }

        if (token.text.size() > best_length) {
            best_length = token.text.size();
            best_match = &token;
        }
    }

    if (best_match) {
        token_t token = *best_match;
        token.src = _scan.location_data;
        token.src.begin = _scan.cursor;
        token.src.length = best_length;
        token.src.end = _scan.cursor + best_length;
        token.text = std::string_view(_scan.cursor, best_length);
        return token;
    }

    if (auto [R, S] = _scan.scan_identifier(); !!R) {
        token_t token;
        token.t = type::id_t;
        token.s = type::id_t | type::leaf_t;
        token.m = mnemonic::noop;
        token.text = {*_scan, S.size()};
        token.src = _scan.location_data;
        token.src.begin = _scan.cursor;
        token.src.length = token.text.size();
        token.src.end = _scan.cursor + token.text.size();
        token.name = component::mnemonic_name(mnemonic::op_operand);
        token.bits.v = 0;
        return token;
    }
    return {};
}


std::string token_t::infos() const
{
    sl::string txt;
    txt << "[" << color::CadetBlue2 << std::format("{:<30}", name) << color::R << "]"
    << color::White << std::format("({:>3d},{:<3d}) ", src.line,src.column) <<color::R
    << color::R << " \"" << color::Yellow  << text << color::R << "\" [" << color::Lime << component::type_name(t)
    << color::R << "] {" << color::LightCyan3 << component::type_name(s) << color::R << "}";

    return *txt;
}


} // namespace sl::lang