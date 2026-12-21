//
// Created by bretzelus on 03/11/2026.
//

#include <lexer/lexer.h>
#include <sl/log.h>

namespace sl::lang {
lexer::config_data::~config_data()
{
    //if (!tokens->empty()) delete [] tokens;
}

lexer::lexer(){}

lexer::~lexer()
{
}

lexer::config_data & lexer::config() { return data;}

rem::code lexer::lcc()
{
    if (data.table == nullptr) {
        log::error << rem::this_location() << log::eol;
        log::write << " config data table is null." << log::eol;
        return rem::NullPtr;
    }

    reset();
    while (!_scanner.eof()) {
        // La fin du "fichier source" est plutôt controllée ici:
        if (!_scanner.skip_ws()) break;
        // -----------------------------------------------------
        auto stop = *_scanner;
        log::write << "scanning at:" << log::eol << _scanner.mark().first << log::eol;
        // On désactive le scanning des nombres litéraux pour voir s'il est possible de la faire depuis token::scan
        // if (auto [R,N] = _scanner.scan_num_expr(); !!R) {
        //     data.token.t = type::number_t;
        //     data.token.s = type::number_t|type::const_t|N.value_type|type::leaf_t;
        //     data.token.m = mnemonic::noop;
        //     data.token.text = N.segment;
        //     data.token.src = _scanner.location_data;
        //     data.token.src.begin = _scanner.cursor;
        //     data.token.src.length = data.token.text.size();
        //     data.token.src.end = _scanner.cursor + data.token.text.size();
        //     data.token.bits.v = 1;
        //     data.token.num = new scanner::numbers(N);
        //     data.token.name = component::mnemonic_name(mnemonic::op_operand);
        //     _scanner.step(data.token.text.size());
        //     accept(data.token);
        //     continue;
        // }
        data.token = data.table->scan(_scanner);
        // if (_data.token) {
        //     log::write << _data.token.infos() << log::eol;
        //     log::write << _data.token.mark() << log::eol;
        // }
        // else

        if (data.token) {
            if (data.token.m == mnemonic::kw_line_comment) {
                if (auto R = skip_line_comment(); !R) {
                    return R;
                }
                continue;
            }
            if (data.token.m == mnemonic::kw_begin_comment) {
                if (auto R = skip_multi_line_comment(); !R) {
                    return R;
                }
                continue;
            }
            switch (data.token.t) {
                case type::id_t:
                    apply_if_factor_expr();
                    break;
                case type::number_t:
                    break;
                default:
                    break;
            }
            accept(data.token);
            _scanner.step(data.token.src.length);
        }
        if (stop == *_scanner) {
            log::error << "no progression..." << log::eol;
            log::write << "[internal] scanner stopped at:" << *_scanner.location_data << log::eol;
            log::write << _scanner.mark().first << log::eol;
            break;
        }
    }

    return rem::Ready;
}

token_t::list & lexer::tokens()
{
    return *data.tokens;
}

token_t::list lexer::dup_tokens() const
{
    return *data.tokens; // Deep copy duplicate ?
}

rem::code lexer::debug_dump() const
{
    log::message << rem::this_location() << log::eol;
    log::write << "Here the tokens:" << log::eol;
    log::write << "---------------------------------------------------------------------------------" << log::eol;
    for (const auto& token : *data.tokens) {
        log::write << token.infos() << log::eol;
    }
    log::write << "---------------------------------------------------------------------------------" << log::eol;
    return rem::Ready;
}



rem::code lexer::apply_if_factor_expr()
{
    if (data.tokens->empty()) {
        return rem::Rejected;
    }

    const auto& prev = data.tokens->back();
    const bool prev_is_factor = (prev.t == type::number_t) || prev.is_identifier();
    if (!prev_is_factor || prev.src.end != data.token.src.begin) {
        return rem::Rejected;
    }

    token_t mul{};
    mul.t = type::binary_t;
    mul.s = type::binary_t | type::operator_t;
    mul.m = mnemonic::op_mul;
    mul.text = "*";
    mul.op = operator_order::product;
    mul.src = data.token.src;
    mul.src.end = data.token.src.begin;
    mul.src.length = 0;
    mul.bits.v = 1;
    mul.bits.m = 1;
    mul.name = component::mnemonic_name(mnemonic::op_mul);
    accept(mul);

    // Adjacent identifier factors are emitted one character at a time:
    // `4ac` becomes `4`, `*`, `a`, `*`, `c`.
    data.token.text = data.token.text.substr(0, 1);
    data.token.src.length = 1;
    data.token.src.end = data.token.src.begin + 1;
    return rem::Ready;
}


rem::code lexer::skip_line_comment()
{
    const auto remaining = static_cast<std::size_t>(_scanner.end - _scanner.cursor);
    if (remaining < 2 || _scanner.cursor[0] != '/' || _scanner.cursor[1] != '/') {
        return rem::Rejected;
    }

    auto cc = _scanner.cursor + 2;
    while (cc != _scanner.end && *cc != '\n' && *cc != '\r') {
        ++cc;
    }

    const auto length = static_cast<std::size_t>(cc - _scanner.cursor);
    _scanner.step(length);
    return rem::Ready;
}

rem::code lexer::skip_multi_line_comment()
{
    const auto remaining = static_cast<std::size_t>(_scanner.end - _scanner.cursor);
    if (remaining < 2 || _scanner.cursor[0] != '/' || _scanner.cursor[1] != '*') {
        return rem::Rejected;
    }

    auto cc = _scanner.cursor + 2;
    while (static_cast<std::size_t>(_scanner.end - cc) >= 2) {
        if (cc[0] == '*' && cc[1] == '/') {
            cc += 2;
            const auto length = static_cast<std::size_t>(cc - _scanner.cursor);
            _scanner.step(length);
            return rem::Ready;
        }
        ++cc;
    }

    log::error << rem::this_location() << log::eol;
    log::write << "unterminated multi-line comment" << log::eol;
    return rem::Failed;
}

void lexer::reset()
{
    _scanner = data.src;
    data.tokens->clear();
    data.token = {};
}


rem::code  lexer::accept(token_t &token)
{
    data.tokens->push_back(token);
    return rem::Accepted;
}


} // sl::lang


/*!
Voici la liste ordonnée complète par priorité décroissante (de la priorité la plus élevée à la plus faible), incluant les opérateurs bit à bit et d'affectation :
1. Opérateurs de portée et d'accès aux membres (::, ., ->)
2. Opérateurs postfixes (factoriel, incrémentation/décrémentation postfixe) (x!, x++, x--)
3. Exposants et racines (^, **, √)
4. Opérateurs unaires préfixes (signe, négation logique, complément bit à bit) (+x, -x, NON, !x, not, ~)
5. Multiplication, division et modulo (*, /, %, //)
6. Addition et soustraction (+, -)
7. Décalage de bits (Bitwise shift) (<<, >>)
8. Opérateurs de comparaison (relationnels) (<, <=, >, >=)
9. Opérateurs d'égalité (==, !=)
10. ET bit à bit (Bitwise AND) (&)
11. OU exclusif bit à bit (Bitwise XOR) (^)
12. OU inclusif bit à bit (Bitwise OR) (|)
13. ET logique (ET, &&, and)
14. OU exclusif logique (OUX, XOR)
15. OU logique (OU, ||, or)
16. Opérateurs d'affectation et composés (=, +=, -=, *=, /=, %=, &=, |=, ^=, <<=, >>=)
 */
