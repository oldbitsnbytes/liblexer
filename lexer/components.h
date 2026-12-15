//
// Created by bretzelus on 10/3/26.
//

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
#include <map>
#include <lexer/exports.h>
#include <sl/colors.h>

namespace sl::lang {
namespace type {

using value = Integers::u64;

static constexpr value void_t        = 0x0000000000000000;
static constexpr value number_t      = 0x0000000000000001;
static constexpr value text_t        = 0x0000000000000002;
static constexpr value voidptr_t     = 0x0000000000000004;
static constexpr value any_t         = 0x0000000000000008;
static constexpr value leaf_t        = 0x0000000000000010;
static constexpr value sign_t        = 0x0000000000000020;
static constexpr value i8_t          = 0x0000000000000040;
static constexpr value i16_t         = 0x0000000000000080;  // 0x7F41
static constexpr value i32_t         = 0x0000000000000100;
static constexpr value i64_t         = 0x0000000000000200;
static constexpr value u8_t          = 0x0000000000000400;
static constexpr value u16_t         = 0x0000000000000800;
static constexpr value u32_t         = 0x0000000000001000;
static constexpr value u64_t         = 0x0000000000002000;
static constexpr value float_t       = 0x0000000000004000;  // real: f32, f64, f128... ^^
static constexpr value var_t         = 0x0000000000008000;  // Ne pas oublier d'ajouter ce type a toutes "variables"
static constexpr value bloc_t        = 0x0000000000010000;
static constexpr value pipe_t        = 0x0000000000020000;
static constexpr value keyword_t     = 0x0000000000040000;
static constexpr value unary_t       = 0x0000000000080000;
static constexpr value prefix_t      = 0x0000000000100000;
static constexpr value postfix_t     = 0x0000000000200000;
static constexpr value operator_t    = 0x0000000000400000;
static constexpr value binary_t      = 0x0000000000800000;
static constexpr value function_t    = 0x0000000001000000;
static constexpr value fptr_t        = 0x0000000002000000;
static constexpr value object_t      = 0x0000000004000000;
static constexpr value pointer_t     = 0x0000000008000000;
static constexpr value type_t        = 0x0000000010000000;
static constexpr value id_t          = 0x0000000020000000;
static constexpr value ref_t         = 0x0000000040000000;
static constexpr value punctuation_t = 0x0000000080000000;
static constexpr value assign_t      = 0x0000000100000000;
static constexpr value bool_t        = 0x0000000200000000;
static constexpr value hex_t         = 0x0000000400000000;
static constexpr value openpair_t    = 0x0000000800000000;
static constexpr value closepair_t   = 0x0000001000000000;
static constexpr value const_t       = 0x0000002000000000;
static constexpr value static_t      = 0x0000008000000000;  ///< Flag set at the parser phase when applicable.
static constexpr value f32_t         = 0x0000010000000000;
static constexpr value f64_t         = 0x0000020000000000;
static constexpr value f128_t        = 0x0000040000000000;
static constexpr value octalformat_t = 0x0000080000000000;
static constexpr value binformat_t   = 0x0000100000000000;
static constexpr value linecomment_t = 0x0000200000000000;
static constexpr value bloccomment_t = 0x0000400000000000;
static constexpr value literal_t     = 0x0000800000000000;  ///< Literal types { number, string/Text };
static constexpr value procedure_t   = 0x0001000000000000;

//...
static constexpr value null_t        = 0x1000000000000000;
static constexpr value integer_t     = lang::type::i8_t | lang::type::i16_t | lang::type::i32_t | lang::type::i64_t;
static constexpr value natural_t     = lang::type::u8_t | lang::type::u16_t | lang::type::u32_t | lang::type::u64_t;
static constexpr value unsigned_t    = natural_t;
}

enum class mnemonic : Integers::u8 {
    kw_null,
    noop,
    op_comparison,
    op_leftshift,
    op_radical,
    op_exponent,
    op_rshift,
    op_decr,
    op_incr,
    op_address,
    op_assign_add,
    op_assign_sub,
    op_assign_mul,
    op_assign_div,
    op_assign_mod,
    op_assign_and,
    op_assign_or,
    op_assign_xor,
    op_assign_c1,
    op_assign_lshift,
    op_assign_rshift,
    op_deref,
    op_less_eq,
    op_greater_eq,
    op_equal,
    op_not_equal,
    op_add,
    op_sub,
    op_mul,
    op_indirection,
    kw_line_comment,
    op_modulo,
    op_less_than,
    op_greater_than,
    op_assign,
    op_binary_and,
    op_binary_or,
    op_binary_xor,
    op_c1,
    op_c2,
    op_binary_not,
    op_logical_and,
    op_logical_or,
    op_open_abs,
    op_close_abs,
    op_open_par,
    op_close_par,
    op_open_index,
    op_close_index,
    op_open_brace,
    op_close_brace,
    kw_begin_comment,
    kw_end_comment,
    op_div,
    op_comma,
    op_scope,
    op_semicolon,
    op_colon,
    op_range,
    op_factorial,
    op_positive,
    op_negative,
    op_squote,
    op_dquote,
    op_ternary,
    op_hash,
    op_eos,
    op_dot,
    kw_return,
    kw_function,
    kw_procedure,
    kw_if,
    kw_pi,
    kw_number,
    kw_u8,
    kw_u16,
    kw_u32,
    kw_u64,
    kw_i8,
    kw_i16,
    kw_i32,
    kw_i64,
    kw_float,
    kw_string,
    kw_then,
    kw_else,
    kw_const,
    kw_include,
    kw_amu,
    op_address_of,
    op_prime,
    kw_do,
    kw_while,
    kw_for,
    kw_until,
    kw_repeat,
    kw_switch,
    kw_case,
    kw_type,
    op_low_hex,
    op_up_hex,
    kw_cosinus,
    kw_arc_cosinus,
    kw_tangent,
    kw_arc_tangent,
    kw_sinus,
    kw_arc_sinus,
    kw_object,
    kw_static,
    kw_this,
    op_unshadow,
    kw_catch,
    kw_throw,
    kw_try,
    kw_bloc_comment,
    kw_identifier,
    kw_numeric,
    kw_void,
    op_operand
};

namespace text {
using value = char*;

constexpr auto kw_void          = "void";
constexpr auto kw_null          = "null";
constexpr auto op_left_shift    = "<<";
constexpr auto op_comparison    = "<=>";
constexpr auto op_radical       = "^/";
constexpr auto op_exponent      = "^";
constexpr auto op_right_shift   = ">>";
constexpr auto op_dec           = "--";
constexpr auto op_inc           = "++";
constexpr auto op_assign_add    = "+=";
constexpr auto op_assign_sub    = "-=";
constexpr auto op_assign_mul    = "*=";
constexpr auto op_assign_div    = "/=";
constexpr auto op_assign_mod    = "%=";
constexpr auto op_assign_and    = "&=";
constexpr auto op_assign_or     = "|=";
constexpr auto op_assign_xor    = "><=";
constexpr auto op_assign_c1     = "`="; // Insérer op_assign_c2 =>  ``=
constexpr auto op_assign_lshift = "<<=";
constexpr auto op_assign_rshift = ">>=";
constexpr auto op_deref         = "->";
constexpr auto op_lesser_equal  = "<=";
constexpr auto op_greater_equal = ">=";
constexpr auto op_equal         = "==";
constexpr auto op_not_equal     = "!=";
constexpr auto op_not_equal_alt = "<>";// != <>
constexpr auto op_addition      = "+";
constexpr auto op_sub           = "-";
constexpr auto op_multiply      = "*";
constexpr auto op_indirection   = "*";
constexpr auto kw_line_comment  = "//";
constexpr auto op_modulo        = "%";
constexpr auto op_xor           = "><";
constexpr auto op_less_than     = "<";
constexpr auto op_greater_than  = ">";
constexpr auto op_assign        = "=";
constexpr auto op_binary_and    = "&";
constexpr auto op_binary_or     = "|";
constexpr auto op_c1            = "`"; ///< compl&eacute;ment &agrave; 1
constexpr auto op_c2            = "``";///< compl&eacute;ment &agrave; 2
constexpr auto op_not           = "!";
constexpr auto op_bool_and      = "&&";
constexpr auto op_bool_or       = "||";
constexpr auto op_abs_begin     = "|<";// |< absolute value expr >|
constexpr auto op_abs_end       = ">|";
constexpr auto op_open_par      = "(";
constexpr auto op_close_par     = ")";
constexpr auto op_open_index    = "[";
constexpr auto op_close_index   = "]";
constexpr auto op_brace_begin   = "{";
constexpr auto op_brace_end     = "}";
constexpr auto op_comment_begin = "/*";
constexpr auto op_comment_end   = "*/";
constexpr auto op_division      = "/";
constexpr auto op_comma         = ",";
constexpr auto op_scope         = "::";
constexpr auto op_semicolon     = ";";
constexpr auto op_colon         = ":";
constexpr auto op_range         = "..";
constexpr auto op_factorial     = "!";
constexpr auto op_positive      = "+";
constexpr auto op_negative      = "-";
constexpr auto op_squote        = "'";  // '
constexpr auto op_dquote        = "\""; // "
constexpr auto op_ternary       = "?";  // ? :
constexpr auto op_hash          = "#";  // #
constexpr auto op_eos           = "$";
constexpr auto op_dot           = ".";
constexpr auto kw_return        = "return";
constexpr auto kw_function      = "function";
constexpr auto kw_procedure     = "procedure";
constexpr auto kw_if            = "if";
constexpr auto kw_pi            = "pi";
constexpr auto kw_number        = "number";
constexpr auto kw_u8            = "u8";
constexpr auto kw_u16           = "u16";
constexpr auto kw_u32           = "u32";
constexpr auto kw_u64           = "u64";
constexpr auto kw_i8            = "i8";
constexpr auto kw_i16           = "i16";
constexpr auto kw_i32           = "i32";
constexpr auto kw_i64           = "i64";
constexpr auto kw_float         = "real";
constexpr auto kw_string        = "string";
constexpr auto kw_then          = "then";
constexpr auto kw_else          = "else";
constexpr auto kw_const         = "const";
constexpr auto kw_include       = "include";
constexpr auto kw_amu           = "amu";    ///< accumulator module unit.
constexpr auto op_address       = "@";
constexpr auto op_prime         = "`"; ///@todo change...
constexpr auto kw_do            = "do";
constexpr auto kw_while         = "while";
constexpr auto kw_for           = "for";
constexpr auto kw_until         = "until";
constexpr auto kw_repeat        = "repeat";
constexpr auto kw_switch        = "switch";
constexpr auto kw_case          = "case";
constexpr auto kw_type          = "type";
constexpr auto kw_low_hex       = "0x";
constexpr auto kw_up_hex        = "0X";
constexpr auto kw_cosinus       = "cos";
constexpr auto kw_arc_cosinus   = "acos";
constexpr auto kw_tangent       = "tan";// tan(4*a*m)  - sin(4ac) sina
constexpr auto kw_arctangent    = "atan";
constexpr auto kw_sinus         = "sin";
constexpr auto kw_arc_sinus     = "asin";
constexpr auto kw_object        = "object";
constexpr auto kw_static        = "static";
constexpr auto kw_this          = "me";
constexpr auto op_unshadow      = ".::"; // If a local variable shadows a higher scoped variable, then this operator will address the variable from within the first bloc where the given variable is scoped.
constexpr auto kw_catch         = "catch";
constexpr auto kw_throw         = "throw";
constexpr auto kw_try           = "try";
constexpr auto kw_identifier    = "id";
constexpr auto kw_numeric       = "num";

}

enum class operator_order {
    scope  = 0,
    assign_rhs=1,
    deref     =2,
    prefix    =3,
    postfix   =4,
    suffix    =4,
    unary     ,
    pair      ,
    exponent  ,
    bits      ,
    product   ,
    addition  ,
    shift     ,
    equality  ,
    comp      ,
    bool_and  ,
    bool_xor  ,
    bool_or   ,
    boolean   ,
    ternary   ,
    comma     ,
    identifier,
    assign    ,
    noop_     ,
};




struct component
{
    static std::map<sl::lang::type::value, const char*> types_table;

    static std::string              type_name(sl::lang::type::value t);
    static sl::lang::type::value   type(const std::string& names);
    static color::pair              colors(mnemonic m);
    static std::string_view         mnemonic_name(mnemonic m);

};
} // namespace sl::lang

bool operator <  (sl::lang::operator_order l, sl::lang::operator_order r);
bool operator >  (sl::lang::operator_order l, sl::lang::operator_order r);
bool operator == (sl::lang::operator_order l, sl::lang::operator_order r);
bool operator != (sl::lang::operator_order l, sl::lang::operator_order r);
