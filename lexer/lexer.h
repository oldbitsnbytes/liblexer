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
#include <sl/lexer/token.h>



namespace sl::lang {


class lexer {
    scanner _scanner{};

public:
    struct config_data {
        std::string_view src{};
        token_table* table{nullptr};
        token_t::list *tokens{nullptr};
        token_t token{};
        ~config_data();
    };

    lexer();
    ~lexer();

    lexer::config_data& config();
    rem::code lcc();
    token_t::list& tokens();
    [[nodiscard]] token_t::list  dup_tokens() const;
    [[nodiscard]] rem::code debug_dump() const;
private:

    rem::code apply_if_factor_expr();
    rem::code skip_line_comment();
    rem::code skip_multi_line_comment();

    void reset();
    rem::code accept(token_t& token);

    lexer::config_data data{};
};


} // namespace sl::lang


