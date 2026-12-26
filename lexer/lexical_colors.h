#pragma once

#include <lexer/token.h>
#include <sl/colors.h>

#include <string>
#include <string_view>

namespace sl::lang {

struct lexical_color_entry {
    type::value mask{type::null_t};
    color::pair colors{color::White, color::R};
    std::string_view name{"default"};
};

class lexical_color_db {
public:
    [[nodiscard]] static const lexical_color_entry& match(const token_t& token);
    [[nodiscard]] static color::pair colors_for(const token_t& token);
    [[nodiscard]] static color::value fg_for(const token_t& token);
    [[nodiscard]] static std::string paint(const token_t& token);
};

} // namespace sl::lang
