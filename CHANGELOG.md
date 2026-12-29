# Changelog

All notable changes to **liblexer** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Lexer playground test case `lex a = 42; b = (4ac);` exercising implicit
  multiplication and `lexer::debug_dump()` through the `libsl` logger.
- Lexical color database (`lexer/lexical_colors.*`) mapping token types
  (comments, numbers, strings, types, keywords, identifiers, pairs,
  punctuation, assignments, operators) to `libsl` colors, with `paint()`
  producing ANSI-colored token text.
- Playground test `lexical color db maps token types` verifying the color
  mapping.
- Colored lexical rendering of the test input emitted to the `libsl` log via
  `lexical_color_db::paint()`.
- `README.md` `Tests Output` section showing the latest test run status,
  HTML-colored lexical output, and color legend.
- `playground` homegrown test framework: `test_case`, `suite`, `check`
  assertions (`equal`, `not_equal`, `is_true`, `is_false`, `fail`) and
  `playground::run()`, built on `sl::string`, `rem::code` and `sl::log`.
- Square root prefix operator (`sqrt` and `√`) backed by the new
  `mnemonic::op_sqrt` in `libsl`, alongside the existing binary radical
  operator (`^/`).
- Single UTF-8 symbol scanning through `scanner::scan_utf8_symbol()` in
  `libsl`; matching table entries are flagged with `bits.u`.
- Line comment skipping (`//`) and block comment skipping (`/* ... */`) in
  `lexer::lcc()`, including `rem::Failed` reporting for unterminated block
  comments.

### Changed

- Updated `libsl` submodule to parse binary, octal and hexadecimal numeric
  literals with non-throwing `std::from_chars` instead of `std::stoi`,
  propagating `rem::Invalid`/`rem::Overflow` errors; base-10 scanning is
  unchanged.
- `token_table::scan()` now logs hard numeric scan errors and rejects the
  token instead of falling back to table/identifier matching.
- Updated `README.md` TODO to reflect the resolved numeric exception issue.
- Reformulated `README.md` project scope wording to remove stale references
  to an unrelated prior project.
- Added a `TODO — Known Issues and Showstoppers` section to `README.md`
  recording the results of the code audit.
- Documented that ambiguous operator lexemes (`+`, `-`, `*`, `!`, `` ` ``)
  are intentionally not disambiguated by the lexer: the duplicate
  prefix/binary/postfix entries stay in the token table, and role resolution
  belongs to the parser / AST construction phase.
- Added the missing `type::assign_t` flag to the plain `=` assignment
  token in `default_tokens_table.h`.
- Reworked `playground` around the new natural-C++ test framework; test
  session output is emitted through the `libsl` logger with `log::enter`
  scopes.
- Updated the `libsl` submodule for the square root mnemonic and UTF-8 symbol
  scanner support.
- Extended playground token expectations with the `bits.u` flag and optional
  numeric metadata requirements.

### Removed

- Removed the built-in `playground/lexer_tests.cxx` suite so tests can be
  defined in the project author's own style.

## Latest tests output:

```text
[main thread] log::file::open :[18:55:40.680]
  [18:55:40.683] File: playground.cxx| Line #147| Function: playground::run()
  Started playground test session.
  test: lexer :: lex a = 42; b = (4ac);
    [18:55:40.683] File: playground.cxx| Line #164| Function: playground::run()
    lexer :: lex a = 42; b = (4ac);
    [Info] file: token.cxx           Line #62   ⨍:sl::lang::token_table::assign()
     Assign default tokens reference table in heap:
    Tokens reference table has 120 entries.
    <✓ Done>
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
      
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
        
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
          
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [Debug] sync'ing
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
            
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
              
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.683] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                
        [18:55:40.683] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.683] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                  
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                   
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [Debug] sync'ing
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                    
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                     
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                      
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    scanning at:
    a = 42; b = (4ac);
      [18:55:40.684] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      [Debug] scanning numeric expression
      [Debug] state:
      a = 42; b = (4ac);
                       
        [18:55:40.684] File: scanner.cxx| Line #629| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [18:55:40.684] File: scanner.cxx| Line #391| Function: sl::lang::scanner::step(std::size_t)
      stepping
    file: lexer.cxx           Line #87   ⨍:sl::lang::lexer::debug_dump()
    Here the tokens:
    ---------------------------------------------------------------------------------
    [operand                       ](  1,1  )  "a" [identifier] {leaf|identifier}
    [assign operator               ](  1,3  )  "=" [binary operator] {operator|binary operator|assign}
    [operand                       ](  1,5  )  "42" [number] {number|leaf|i8|const}
    [semicolon punctuation         ](  1,7  )  ";" [punctuation] {punctuation}
    [operand                       ](  1,9  )  "b" [identifier] {leaf|identifier}
    [assign operator               ](  1,11 )  "=" [binary operator] {operator|binary operator|assign}
    [left-parenthesis              ](  1,13 )  "(" [opening pair] {operator|binary operator|opening pair}
    [operand                       ](  1,14 )  "4" [number] {number|leaf|i8|const}
    [mul                           ](  1,15 )  "*" [binary operator] {operator|binary operator}
    [operand                       ](  1,15 )  "a" [identifier] {leaf|identifier}
    [mul                           ](  1,16 )  "*" [binary operator] {operator|binary operator}
    [operand                       ](  1,16 )  "c" [identifier] {leaf|identifier}
    [right-parenthesis             ](  1,17 )  ")" [closing pair] {operator|binary operator|closing pair}
    [semicolon punctuation         ](  1,18 )  ";" [punctuation] {punctuation}
    ---------------------------------------------------------------------------------
    Lexical coloring:
    a=42;b=(4*a*c);
  test: lexer :: lexical color db maps token types
    [18:55:40.684] File: playground.cxx| Line #164| Function: playground::run()
    lexer :: lexical color db maps token types
  2/2 tests passed.
  [Info] <✓ Done>
log::file::close filesystem @18:55:41.180 : [🌟 Success ].
```

## [0.1.0] - 2026-12-18

### Added

- Initial import of the `liblexer` sources: token model, token table, lexer
  pipeline, default tokens table, and the `playground` executable.
- `libsl++` Git submodule under `libs/libsl`, providing the shared `sl::lang`
  scanner, component types, logging, string, and object utilities.
- Explicit `SHARED` build for the `libsl` submodule library.

### Changed

- Updated `lexer/token.h` to rely on the scanner and component definitions
  provided by the `libsl` base library.
- Updated the `libsl` submodule pointer after the explicit `SHARED` build change.

### Removed

- Removed the duplicate `lexer/components.h` and `lexer/components.cxx` files;
  their definitions now live in `libsl`.
- Disabled the `libsl` submodule's own `playground` executable; development
  now uses the `playground` provided by `liblexer`.

[Unreleased]: https://github.com/oldbitsnbytes/liblexer/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/oldbitsnbytes/liblexer/releases/tag/v0.1.0
