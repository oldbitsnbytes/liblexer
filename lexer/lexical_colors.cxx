#include <lexer/lexical_colors.h>

#include <array>

namespace sl::lang {

namespace {

// Order matters: the first matching entry wins. More specific semantic flags
// (type, assign, pairs, ...) must therefore appear before generic ones
// (keyword, operator, ...).
const std::array<lexical_color_entry, 13> lexical_colors{{
    {type::linecomment_t, {color::Grey54, color::R}, "comment"},
    {type::bloccomment_t, {color::Grey54, color::R}, "comment"},
    {type::number_t, {color::Orange1, color::R}, "number"},
    {type::text_t, {color::LightSalmon1, color::R}, "string"},
    {type::type_t, {color::SpringGreen2, color::R}, "type"},
    {type::keyword_t, {color::SteelBlue1, color::R}, "keyword"},
    {type::id_t, {color::White, color::R}, "identifier"},
    {type::openpair_t, {color::Yellow2, color::R}, "opening pair"},
    {type::closepair_t, {color::Yellow2, color::R}, "closing pair"},
    {type::punctuation_t, {color::Grey70, color::R}, "punctuation"},
    {type::assign_t, {color::HotPink, color::R}, "assignment"},
    {type::operator_t, {color::OrangeRed1, color::R}, "operator"},
    {type::null_t, {color::White, color::R}, "default"},
}};

bool is_comment(const token_t& token)
{
    return token.m == mnemonic::kw_line_comment
        || token.m == mnemonic::kw_begin_comment
        || token.m == mnemonic::kw_end_comment
        || (token.s & (type::linecomment_t | type::bloccomment_t)) != 0;
}

} // namespace

const lexical_color_entry& lexical_color_db::match(const token_t& token)
{
    if (is_comment(token)) {
        return lexical_colors[0];
    }

    const auto flags = token.s | token.t;
    for (const auto& entry : lexical_colors) {
        if (entry.mask == type::null_t) continue;
        if ((flags & entry.mask) != 0) return entry;
    }
    return lexical_colors.back();
}

color::pair lexical_color_db::colors_for(const token_t& token)
{
    return match(token).colors;
}

color::value lexical_color_db::fg_for(const token_t& token)
{
    return match(token).colors.Fg;
}

std::string lexical_color_db::paint(const token_t& token)
{
    const auto colors = colors_for(token);
    return color::ansi::pair(colors) + std::string(token.text) + color::ansi::reset_fg();
}

} // namespace sl::lang
