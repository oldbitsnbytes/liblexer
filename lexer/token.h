////////////////////////////////////////////////////////////////////////////////////////////
//   Copyright (C) ...,2025,... by Serge Lussier
//   serge.lussier@oldbitsnbytes.club / lussier.serge@gmail.com
//   ----------------------------------------------------------------------------------
//   Unless otherwise specified, all Codes and files in this project is written
//   by the author and owned by the author (Serge Lussier), unless otherwise specified.
//   ----------------------------------------------------------------------------------
//   Copyrights from authors other than Serge Lussier also apply here.
//   Open source FREE licences also apply to the code from the author (Serge Lussier)
//   ----------------------------------------------------------------------------------
//   Usual GNU FREE GPL-1,2, MIT... or whatever -  apply to this project.
//   ----------------------------------------------------------------------------------
//   NOTE : All source code that I am the only author, I reserve for myself, the rights to
//   make it to restricted private license.
////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------


#pragma once
#include <memory>
#include <sl/string.h>
#include <sl/scanner.h>


namespace sl::lang {

struct token_t {
    using list = std::vector<token_t>;
    sl::lang::type::value  t{sl::lang::type::null_t};
    sl::lang::type::value  s{sl::lang::type::null_t};
    sl::lang::mnemonic     m{sl::lang::mnemonic::kw_null};
    std::string_view        text{sl::lang::text::kw_null};
    sl::lang::operator_order op{sl::lang::operator_order::noop_};
    sl::string::location<> src{};
    struct prop_bits
    {
        uint8_t v: 1; // This token is a usable value into expression.
        uint8_t s: 1; // Post semantic parser: Left-Value Assignable Object
        uint8_t m: 1; // Virtual multiply operator. ( ex.: "4ac" => 4*a*c )
        uint8_t u: 1; // This token is a single utf-8 symbol { ex.:π,➪, ... }
    }bits{.v=0,.s=0,.m=0,.u=0};

    std::string_view name{"unknown"};
    explicit operator bool() const { return t != type::null_t; }
    [[nodiscard]] std::string infos() const;

    [[nodiscard]] bool is_operator() const { return s & type::operator_t; }
    [[nodiscard]] bool is_keyword() const { return s & type::keyword_t; }
    [[nodiscard]] bool is_type() const { return s & type::type_t; }
    [[nodiscard]] bool is_punctuation() const { return s & type::punctuation_t; }
    [[nodiscard]] bool is_identifier() const { return s & type::id_t; }
    [[nodiscard]] bool is_integer() const { return s & type::integer_t; }
    std::string mark();

    std::shared_ptr<scanner::numbers> num{};
};


class token_table {
    std::unique_ptr<token_t::list> tokens_reference_table{};

public:
    token_table();
    token_table(const token_table& other);
    token_table& operator=(const token_table& other);
    token_table(token_table&&) noexcept = default;
    token_table& operator=(token_table&&) noexcept = default;
    virtual ~token_table();

    virtual rem::code assign();
    virtual token_t scan(scanner& _scan);
};
} // sl::lang
