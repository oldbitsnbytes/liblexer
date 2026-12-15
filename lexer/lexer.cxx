//
// Created by bretzelus on 03/11/2026.
//

#include <sl/lexer/lexer.h>
#include <sl/logbook/book.h>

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
        book::error << rem::this_location() << book::eol;
        book::write << " config data table is null." << book::eol;
        return rem::NullPtr;
    }

    reset();
    while (!_scanner.eof()) {
        // La fin du "fichier source" est plutôt controllée ici:
        if (!_scanner.skip_ws()) break;
        // -----------------------------------------------------
        auto stop = *_scanner;
        book::write << "scanning at:" << book::eol << _scanner.mark() << book::eol;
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
        //     book::write << _data.token.infos() << book::eol;
        //     book::write << _data.token.mark() << book::eol;
        // }
        // else

        if (data.token) {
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
            book::error << "no progression..." << book::eol;
            book::write << "[internal] scanner stopped at:" << *_scanner.location_data << book::eol;
            book::write << _scanner.mark() << book::eol;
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
    book::message << rem::this_location() << book::eol;
    book::write << "Here the tokens:" << book::eol;
    book::write << "---------------------------------------------------------------------------------" << book::eol;
    for (const auto& token : *data.tokens) {
        book::write << token.infos() << book::eol;
    }
    book::write << "---------------------------------------------------------------------------------" << book::eol;
    return rem::Ready;
}



rem::code lexer::apply_if_factor_expr()
{
    book::debug << rem::this_location() << book::eol;

    if (data.tokens->empty()) {
        book::info << color::Yellow << "tokens list " << rem::Empty << book::eol;
        return rem::Rejected;
    }
    if (auto  back_token = data.tokens->back(); back_token.num) {
        book::info << "numeric literal backtoken: " << back_token.infos() << book::eol;
        if (std::isspace(*back_token.src.end) && back_token.src.end != data.token.src.begin) {
            book::info << " whitespace after backtoken: " << book::eol <<  back_token.mark() << book::eol;
            return rem::Rejected;
        }
        token_t id_token = data.token;
        data.token.bits.m = 1;
        data.token.bits.v = 1;
        data.token.src.end = data.token.src.begin;
        data.token.m = mnemonic::op_mul;
        accept(data.token);
        data.token = id_token;
        accept(data.token);
        _scanner.step(1);
        return rem::Ready;
    }
    return rem::Rejected;;
}


rem::code lexer::skip_line_comment()
{
    return rem::NotImplemented;
}

rem::code lexer::skip_multi_line_comment()
{
    return rem::NotImplemented;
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
