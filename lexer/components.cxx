#include <sl/lexer/components.h>

#include "token.h"

namespace sl::lang {
namespace {
std::map<type::value, const char*> types={
    {type::void_t         ,"void"       },
    {type::number_t       ,"number"     },
    {type::text_t         ,"text"       },
    {type::voidptr_t      ,"void ptr"   },
    {type::any_t          ,"any"        },
    {type::leaf_t         ,"leaf"       },
    {type::sign_t         ,"sign"       },
    {type::i8_t           ,"i8"         },
    {type::i16_t          ,"i16_t"      },
    {type::i32_t          ,"i32"        },
    {type::i64_t          ,"i64"        },
    {type::u8_t           ,"u8"         },
    {type::u16_t          ,"u16"        },
    {type::u32_t          ,"u32"        },
    {type::u64_t          ,"u64"        },
    {type::float_t        ,"float"      },
    {type::var_t          ,"var"        },
    {type::bloc_t         ,"bloc"       },
    {type::pipe_t         ,"pipe"       },
    {type::keyword_t      ,"keyword"    },
    {type::unary_t        ,"unary"      },
    {type::prefix_t       ,"prefix"     },
    {type::postfix_t      ,"postfix"    },
    {type::operator_t     ,"operator"   },
    {type::binary_t       ,"binary operator"},
    {type::function_t     ,"function"   },
    {type::fptr_t         ,"function pointer"},
    {type::object_t       ,"object"     },
    {type::pointer_t      ,"pointer"    },
    {type::type_t         ,"type"       },
    {type::id_t           ,"identifier" },
    {type::ref_t          ,"reference"  },
    {type::punctuation_t  ,"punctuation"},
    {type::assign_t       ,"assign"     },
    {type::bool_t         ,"boolean"    },
    {type::hex_t          ,"hexadecimal" },
    {type::openpair_t     ,"opening pair"},
    {type::closepair_t    ,"closing pair"},
    {type::const_t        ,"const"      },
    {type::static_t       ,"static"     },
    {type::f32_t          ,"f32"        },
    {type::f64_t          ,"f64"        },
    {type::f128_t         ,"f128"       },
    {type::octalformat_t  ,"octal format"},
    {type::binformat_t    ,"binary format"},
    {type::linecomment_t  ,"line comment"},
    {type::bloccomment_t  ,"bloc comment"},
    {type::literal_t      ,"literal"    },
    {type::procedure_t    ,"procedure"  },
    {type::null_t         ,"null"       },
    {type::integer_t      ,"integer"    },
    {type::natural_t      ,"natural"    },
    {type::unsigned_t     ,"unsigned"   },
};


}

std::map<sl::lang::mnemonic,std::string_view> mnemonic_dictionary = {
    {mnemonic::kw_null,           "null"},
    {mnemonic::noop,              "no operation"},
    {mnemonic::op_comparison,     "comparison"},
    {mnemonic::op_leftshift,      "leftshift"},
    {mnemonic::op_radical,        "radical"},
    {mnemonic::op_exponent,       "exponent"},
    {mnemonic::op_rshift,         "rshift"},
    {mnemonic::op_decr,           "decr"},
    {mnemonic::op_incr,           "incr"},
    {mnemonic::op_address,        "address"},
    {mnemonic::op_assign_add,     "assign_add"},
    {mnemonic::op_assign_sub,     "assign_sub"},
    {mnemonic::op_assign_mul,     "assign_mul"},
    {mnemonic::op_assign_div,     "assign_div"},
    {mnemonic::op_assign_mod,     "assign_mod"},
    {mnemonic::op_assign_and,     "assign_and"},
    {mnemonic::op_assign_or,      "assign_or"},
    {mnemonic::op_assign_xor,     "assign_xor"},
    {mnemonic::op_assign_c1,      "assign_c1"},
    {mnemonic::op_assign_lshift,  "assign_lshift"},
    {mnemonic::op_assign_rshift,  "assign_rshift"},
    {mnemonic::op_deref,          "deref"},
    {mnemonic::op_less_eq,        "less_eq"},
    {mnemonic::op_greater_eq,     "greater_eq"},
    {mnemonic::op_equal,          "equal"},
    {mnemonic::op_not_equal,      "not_equal"},
    {mnemonic::op_add,            "add"},
    {mnemonic::op_sub,            "sub"},
    {mnemonic::op_mul,            "mul"},
    {mnemonic::op_indirection,    "indirection"},
    {mnemonic::kw_line_comment,   "line_comment"},
    {mnemonic::op_modulo,         "modulo"},
    {mnemonic::op_less_than,      "less_than"},
    {mnemonic::op_greater_than,   "greater_than"},
    {mnemonic::op_assign,         "assign"},
    {mnemonic::op_binary_and,     "binary_and"},
    {mnemonic::op_binary_or,      "binary_or"},
    {mnemonic::op_binary_xor,     "binary_xor"},
    {mnemonic::op_c1,             "c1"},
    {mnemonic::op_c2,             "c2"},
    {mnemonic::op_binary_not,     "binary_not"},
    {mnemonic::op_logical_and,    "logical_and"},
    {mnemonic::op_logical_or,     "logical_or"},
    {mnemonic::op_open_abs,       "open_abs"},
    {mnemonic::op_close_abs,      "close_abs"},
    {mnemonic::op_open_par,       "open_par"},
    {mnemonic::op_close_par,      "close_par"},
    {mnemonic::op_open_index,     "open_index"},
    {mnemonic::op_close_index,    "close_index"},
    {mnemonic::op_open_brace,     "open_brace"},
    {mnemonic::op_close_brace,    "close_brace"},
    {mnemonic::kw_begin_comment,  "begin_comment"},
    {mnemonic::kw_end_comment,    "end_comment"},
    {mnemonic::op_div,            "div"},
    {mnemonic::op_comma,          "comma"},
    {mnemonic::op_scope,          "scope"},
    {mnemonic::op_semicolon,      "semicolon"},
    {mnemonic::op_colon,          "colon"},
    {mnemonic::op_range,          "range"},
    {mnemonic::op_factorial,      "factorial"},
    {mnemonic::op_positive,       "positive"},
    {mnemonic::op_negative,       "negative"},
    {mnemonic::op_squote,         "squote"},
    {mnemonic::op_dquote,         "dquote"},
    {mnemonic::op_ternary,        "ternary"},
    {mnemonic::op_hash,           "hash"},
    {mnemonic::op_eos,            "eos"},
    {mnemonic::op_dot,            "dot"},
    {mnemonic::kw_return,         "return"},
    {mnemonic::kw_function,       "function"},
    {mnemonic::kw_procedure,      "procedure"},
    {mnemonic::kw_if,             "if"},
    {mnemonic::kw_pi,             "pi"},
    {mnemonic::kw_number,         "number"},
    {mnemonic::kw_u8,             "u8"},
    {mnemonic::kw_u16,            "u16"},
    {mnemonic::kw_u32,            "u32"},
    {mnemonic::kw_u64,            "u64"},
    {mnemonic::kw_i8,             "i8"},
    {mnemonic::kw_i16,            "i16"},
    {mnemonic::kw_i32,            "i32"},
    {mnemonic::kw_i64,            "i64"},
    {mnemonic::kw_float,          "float"},
    {mnemonic::kw_string,         "string"},
    {mnemonic::kw_then,           "then"},
    {mnemonic::kw_else,           "else"},
    {mnemonic::kw_const,          "const"},
    {mnemonic::kw_include,        "include"},
    {mnemonic::kw_amu,            "amu"},
    {mnemonic::op_address_of,     "address_of"},
    {mnemonic::op_prime,          "prime"},
    {mnemonic::kw_do,             "do"},
    {mnemonic::kw_while,          "while"},
    {mnemonic::kw_for,            "for"},
    {mnemonic::kw_until,          "until"},
    {mnemonic::kw_repeat,         "repeat"},
    {mnemonic::kw_switch,         "switch"},
    {mnemonic::kw_case,           "case"},
    {mnemonic::kw_type,           "type"},
    {mnemonic::op_low_hex,        "low_hex"},
    {mnemonic::op_up_hex,         "up_hex"},
    {mnemonic::kw_cosinus,        "cosinus"},
    {mnemonic::kw_arc_cosinus,    "arc_cosinus"},
    {mnemonic::kw_tangent,        "tangent"},
    {mnemonic::kw_arc_tangent,    "arc_tangent"},
    {mnemonic::kw_sinus,          "sinus"},
    {mnemonic::kw_arc_sinus,      "arc_sinus"},
    {mnemonic::kw_object,         "object"},
    {mnemonic::kw_static,         "static"},
    {mnemonic::kw_this,           "this"},
    {mnemonic::op_unshadow,       "unshadow"},
    {mnemonic::kw_catch,          "catch"},
    {mnemonic::kw_throw,          "throw"},
    {mnemonic::kw_try,            "try"},
    {mnemonic::kw_bloc_comment,   "bloc_comment"},
    {mnemonic::kw_identifier,     "identifier"},
    {mnemonic::kw_numeric,        "numeric"},
    {mnemonic::kw_void,           "void"},
    {mnemonic::op_operand,        "operand"}
};
}
std::string_view sl::lang::component::mnemonic_name(sl::lang::mnemonic m)
{
    const auto it = mnemonic_dictionary.find(m);
    if (it != mnemonic_dictionary.end())
        return it->second;
    return "unknown";
}


std::string sl::lang::component::type_name(sl::lang::type::value t)
{
    sl::string str;
    u64 bits = t;
    for (u64 n=0;n<64;n++)
    {
        if(u64 bit = static_cast<u64>(1)<<n; bit & bits)
        {
            const auto it = types[bit];
            if (!str.empty()) str << "|";
            if (it)
                str << it;
            bits &= ~bit;
            if (bits == 0)
                break;
        }
    }
    return *str;
}




/**
* Converts a lexeme type name into a corresponding bit-encoded `lang::type` enum.
* The method splits the given `lex_type_name` string using the delimiter `:`
* and maps each token to its corresponding enum value from `lang_component::type_enums`.
* The resulting bitwise combination of the mapped values is returned as a `lang::type`.
*
* @param lex_type_name The string representing the lexeme type name,
*                      where tokens are delimited by `:`.
* @return A `lang::type` enum bit-encoded value representing the combination of resolved types.
*         If the `lex_type_name` cannot be parsed or mapped, returns `lang::type::Null`.
*/
sl::lang::type::value sl::lang::component::type(const std::string &names)
{
    sl::string str = names;
    sl::string::token::list list;
    Integers::u64 bits = 0;

    if(!str.tokenize(list, false,"|")) return lang::type::null_t;
    for(auto S: list)
    {
        for(auto const& [k,v] : types)
        {
            if(std::strcmp(v, (*S).c_str()) == 0) bits |= k;
        }
    }
    return bits;
}

bool operator < (sl::lang::operator_order l, sl::lang::operator_order r)
{
    return static_cast<int>(l) < static_cast<int>(r);
}

bool operator > (sl::lang::operator_order l, sl::lang::operator_order r)
{
    return static_cast<int>(l) > static_cast<int>(r);
}

bool operator == (sl::lang::operator_order l, sl::lang::operator_order r)
{
    return static_cast<int>(l) == static_cast<int>(r);
}


bool operator != (sl::lang::operator_order l, sl::lang::operator_order r)
{
    return static_cast<int>(l) != static_cast<int>(r);
}

