//
// Created by Serge Lussier on 2026-10-03.
//

#include <sl/lexer/token.h>
#include <sl/logbook/book.h>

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

token_table::~token_table()
{
    if (!tokens_reference_table) return;
    for (auto& tk: *tokens_reference_table) {
        if (tk.num) delete tk.num;
    }
    delete tokens_reference_table;
}



rem::code token_table::assign()
{
    book::info << rem::this_location() << book::eol;
    book::write << " Assign default tokens reference table in heap:" << book::eol;
    tokens_reference_table = new token_t::list();
    *tokens_reference_table ={
#include <lexer/default_tokens_table.h>
 
    };
    book::write << "Tokens reference table has " << color::Yellow << (int)tokens_reference_table->size() << color::Reset << " entries." << book::eol;
    book::write << rem::Done << book::eol;
    return rem::Done;
}

token_t token_table::scan(lang::scanner& _scan)
{
    sl::string l = ".";
    _scan.skip_ws();
    if (_scan.eof()) return {};
    int count=0;
    for (auto token : *tokens_reference_table) {
        ++count;
        l << ".";
        auto src = *_scan;   // just like auto src = _scan.cursor;
        auto ref = token.text.begin();
        auto ref_end = token.text.end();
        while ((ref != ref_end) && (src != _scan.end)) {
            if (*src == *ref) {
                ++src; ++ref; continue;
            }
            break;
        }
        if (ref == ref_end) {
            if (*src && !isspace(*src)) {
                if (token.s & (type::keyword_t|type::type_t)) {

                    continue;
                }
            }

            token.src = _scan.location_data;
            token.src.length = token.text.size();
            token.src.begin = _scan.cursor;
            token.text = std::string_view(_scan.cursor, token.text.size());
            token.src.end = _scan.cursor + token.text.size();

            //_scan.step(token.text.size());
            return token;
        }
    }
    token_t token;

    if (auto [R,S] = _scan.scan_identifier(); !!R) {
        token.t = type::id_t;
        token.s = type::id_t|type::leaf_t;
        token.m = mnemonic::noop;
        token.text = {*_scan, S.size()};
        token.src = _scan.location_data;
        token.src.begin = _scan.cursor;
        token.src.length = token.text.size();
        token.src.end = _scan.cursor + token.text.size();
        token.name = component::mnemonic_name(mnemonic::op_operand);
        //_scan.step(token.text.size());
        token.bits.v = 0;
        return token;
    }
    if (auto [R,N] = _scan.scan_num_expr(); !!R) {
        token.t = type::number_t;
        token.s = type::number_t|type::const_t|N.value_type|type::leaf_t;
        token.m = mnemonic::noop;
        token.text = N.segment;
        token.src = _scan.location_data;
        token.src.begin = _scan.cursor;
        token.src.length = token.text.size();
        token.src.end = _scan.cursor + token.text.size();
        token.bits.v = 1;
        token.num = new scanner::numbers(N);
        token.name = component::mnemonic_name(mnemonic::op_operand);
        //_scan.step(token.text.size());
        return token;
    }
    return {};
}


token_t::~token_t()
{
    ;//delete num;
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