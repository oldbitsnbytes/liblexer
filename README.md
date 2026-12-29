# liblexer

A small C++23 lexical analysis library that turns source text into a stream of
typed tokens. It is the lexer foundation for the future interpreter, intentionally
kept separate from parsing, AST construction, and execution.

**Author:** Serge Lussier (oldbitsnbytes)

---

## Project Scope

`liblexer` is a **lexer library only**:

- **In scope:** source scanning, token definitions, token metadata, source
  locations, numeric literals, identifiers, keywords/types, operators,
  punctuation, and virtual/implicit multiplication tokens.
- **Out of scope:** parser, AST, evaluator, interpreter, and runtime execution.
  Those belong to a separate interpreter-style project that will consume the token
  stream produced here.

The shared scanner, component types, logging, string utilities, and object
helpers live in the `libsl` submodule (`libs/libsl`). `liblexer` uses those
components through `<sl/...>` rather than maintaining duplicate definitions.

---

## Features

- **Typed token model** with semantic flags, mnemonics, precedence/operator
  order, property bits, source locations, and owned numeric metadata.
- **Table-driven matching** for keywords, types, operators, and punctuation.
- **Longest-prefix token matching** with word-boundary checks for word-like
  tokens.
- **Ambiguous operator lexemes are intentionally left unresolved by the
  lexer**: duplicate entries sharing a text (e.g. `+`, `-`, `*`, `!`, `` ` ``)
  keep their distinct prefix/binary/postfix definitions in the token table;
  resolving their role is the responsibility of the parser / AST construction
  phase, not the lexer.
- **Numeric literal scanning** through `libsl`:
  - hexadecimal (`0x...`) first
  - binary (`0b...`) second
  - octal third
  - decimal/real last
- **Identifier fallback** for names not matched by the keyword/type table.
- **Single UTF-8 symbol scanning** for table entries such as `π` and `√`,
  automatically flagged with the `bits.u` property.
- **Square root prefix operator** (`sqrt` and `√`) alongside the binary
  radical operator (`^/`).
- **Comment skipping**:
  - line comments starting with `//` until end of line or EOF;
  - block comments `/* ... */`, including multi-line comments through a
    single block comment.
  - an unterminated block comment logs an error and returns `rem::Failed`.
- **Implicit multiplication by adjacency**, producing zero-width virtual `*`
  tokens:
  - `4ac` produces `4`, virtual `*`, `a`, virtual `*`, `c`
  - `4 ac` is not implicit multiplication
- **Lexical color database** (`lexer/lexical_colors.*`): maps token types to
  `libsl` colors (`color::pair`/`color::value`) and can render ANSI-colored
  token text through `lexical_color_db::paint()`.
- **`playground` test framework**: lightweight homegrown test runner and
  assertion helpers built on `libsl` (`sl::string`, `rem::code`, `sl::log`),
  using ordinary C++ objects and functions.
- **No third-party code vendored into `liblexer`**: the core implementation uses
  C++23 standard library facilities and the shared `libsl` submodule.
- Shared library, logging, and build configuration are currently provided by
  the project CMake setup and `libsl`.

---

## Architecture

### `sl::lang::token_t`

Value type representing one lexical token:

| Member | Purpose |
|---|---|
| `t` | Token type bits (`number_t`, `id_t`, `operator_t`, etc.) |
| `s` | Semantic/type flags (`keyword_t`, `type_t`, `const_t`, `leaf_t`, ...) |
| `m` | Mnemonic (`op_mul`, `kw_if`, `kw_return`, ...) |
| `text` | View of the source lexeme |
| `op` | Operator precedence/order |
| `src` | Source location range (`begin`, `end`, `length`, line/column) |
| `bits` | Property bits: `v` value, `s` lvalue-assignable, `m` virtual multiply, `u` single UTF-8 symbol |
| `name` | Human-readable token name |
| `num` | Shared numeric metadata (`std::shared_ptr<scanner::numbers>`) |

`token_t::operator bool()` tests token validity through `t != type::null_t`,
so zero-width virtual tokens are still valid tokens.

### `sl::lang::token_table`

Owns a reference list of token definitions:

- `assign()` loads the default token table from
  `lexer/default_tokens_table.h`.
- `scan(scanner&)` performs:
  1. whitespace skipping and EOF detection;
  2. numeric literal scanning;
  3. longest-prefix token-table matching with identifier word-boundary checks;
  4. identifier fallback.
- `token_table` supports deep copy and move operations safely.

### `sl::lang::lexer`

Drives the tokenization loop:

- `config()` exposes source text, token table, and output token list.
- `lcc()` runs the lexer over the configured source.
- `tokens()` returns the produced token list.
- `dup_tokens()` returns a copy of the token list.
- `debug_dump()` writes token diagnostics through the shared `libsl` logging
  system.

The lexer also handles implicit multiplication through
`apply_if_factor_expr()`, inserting complete zero-width virtual `*` tokens at
adjacent factor boundaries.

---

## Repository Layout

```text
lexer/
  lexer.h / lexer.cxx            Lexer pipeline and implicit multiplication
  token.h / token.cxx            Token model, token table, scanning
  lexical_colors.h / .cxx        Token-type color database for syntax coloring
  default_tokens_table.h         Default keyword/operator/type definitions
  exports.h                      Export/compiler compatibility definitions

playground/
  main.cxx                       Calls playground::run()
  playground.h / playground.cxx  Mini C++ test framework (suite, check, run)

libs/libsl/                      Shared scanner/components/logging submodule
CMakeLists.txt                   Library and playground build configuration
CHANGELOG.md                     Project change history
README.md                        This file
```

---

## Building

Requirements:

- CMake
- A C++23-capable compiler
- Git submodules initialized
- System libraries referenced by the current CMake configuration
  (`sqlite3`, `dl`)

Clone with submodules:

```sh
git clone --recurse-submodules https://github.com/oldbitsnbytes/liblexer.git
cd liblexer
```

If already cloned:

```sh
git submodule update --init --recursive
```

Configure and build:

```sh
cmake -S . -B bin
cmake --build bin -j
```

This builds:

- `libsl` from `libs/libsl`
- `liblexer`
- the `playground` executable at `bin/playground/playground`

---

## Running the Playground

The playground is the project's lightweight homegrown test framework, built
on `libsl` (`sl::string`, `rem::code`, `sl::log`) rather than an external
library. Tests are ordinary C++ functions registered through `playground::suite`
objects, with assertions provided by `playground::check`. It prints
`[ PASS ]` / `[ FAIL ]` per case and exits non-zero if any case fails.

```sh
./bin/playground/playground
```

A test case looks like:

```cpp
const playground::suite lexer_suite{"lexer", {
    {"integer literal", [] {
        // ...
        playground::check::equal(tokens[0].text, "42");
        return rem::Success;
    }},
}};
```

The playground currently includes lexer test cases that lex
`a = 42; b = (4ac);`, write the resulting token dump through the `libsl`
logger, and verify the lexical color database; additional suites can be
registered as work progresses.

---

## Tests Output

Latest playground run:

```text
[ PASS ] lexer :: lex a = 42; b = (4ac);
[ PASS ] lexer :: lexical color db maps token types
```

Colored lexical output for `a = 42; b = (4ac);` (rendered with the
`lexical_color_db::paint()` colors; the logger also writes the ANSI-escaped
form to `playground_logs.log`):

![Colored lexical output: a=42;b=(4*a*c);](docs/lexical_colors.svg)

Color legend:

- identifiers: `White` (`#ffffff`)
- assignments: `HotPink` (`#ff5faf`)
- numbers: `Orange1` (`#ffaf00`)
- operators: `OrangeRed1` (`#ff5f00`)
- pairs: `Yellow2` (`#d7ff00`)
- punctuation: `Grey70` (`#b2b2b2`)

---

## Library Usage

Core setup sequence:

```cpp
#include <lexer/lexer.h>

sl::lang::token_table table;
table.assign();

sl::lang::token_t::list tokens;

sl::lang::lexer lexer;
lexer.config().table = &table;
lexer.config().tokens = &tokens;
lexer.config().src = "if(x) return 4ac;";

lexer.lcc();

for (const auto& token : tokens) {
    // token.text, token.t, token.s, token.m, token.op, token.src, ...
}
```

See `playground/playground.cxx` for the test framework runner and `libsl`
logging initialization and diagnostics.

---

## Current Status and Limitations

`liblexer` is an early rewrite (`0.1.0`) and its API is still evolving.

Implemented:

- homegrown `playground` test framework built on `libsl`
- token model and reference table
- longest-prefix operator/keyword matching with word boundaries
- numeric literal priority through `libsl`
- square root prefix operator and binary radical operator
- single UTF-8 symbol recognition
- implicit multiplication virtual tokens
- line and block comment skipping
- safe token numeric ownership

Still planned or incomplete:

- further lexer configuration/copy-move hardening
- build-system cleanup and warning/sanitizer configurations

---

## TODO — Known Issues and Showstoppers

Audit notes from code review (not yet fixed):

### Showstoppers

- **Uncaught exceptions in numeric scanning**: `scanner::numbers` uses
  `std::stoi` for hexadecimal, binary and octal literals. Large literals
  (e.g. `0x80000000`) throw `std::out_of_range`, and identifiers whose
  `b`/`B` prefix is followed only by binary digits (e.g. `b1`, `B10`,
  `b101`) throw `std::invalid_argument` because `scan_base2()` includes the
  `b`/`B` prefix in the buffer passed to `std::stoi` (`b2`/`B2` are rejected
  by the base-2 digit check and lex as identifiers). Neither
  `token_table::scan()` nor `lexer::lcc()` catches these exceptions.
- **Out-of-bounds reads / undefined behavior on `std::string_view`**:
  - `scanner::scan_identifier()` loops with `while (cc <= end)` and reads
    `*cc` at `end`; over a non-terminated view it can include a character
    beyond the view.
  - Numeric scanners read `*a` after `a` reaches `end`
    (`std::toupper(*a)`, `isdigit(*a)`, `*a == '\''`, etc.).
  - `scanner::skip_ws()` and `scanner::sync()` dereference `*cc` after
    incrementing past a trailing `\n`/`\r`.
  - `scanner::mark()` returns `{line.data(), ...}`, converting a
    non-null-terminated pointer to `std::string`; `lexer::lcc()` calls it on
    every token. It also logs the rest of the source instead of only the
    current line.
  - `<cctype>` functions receive possibly-negative `char` values (UB on
    non-ASCII/invalid bytes).
  - `token_t::mark()` is broken in the same way (currently unused), and
    `scanner::scan_literal()` has similar end-pointer issues (not wired into
    the lexer).
- **Silent truncation in `lexer::lcc()`**: when `token_table::scan()` returns
  an invalid token (unknown character such as `~`, malformed number such as
  `1.2.3`, valid UTF-8 symbol absent from the table), the scanner does not
  progress; `lcc()` breaks and returns `rem::Ready`. The rest of the source
  is silently dropped with no error token or failure code.
- **Incomplete configuration**: `lcc()` does not check `data.tokens` for
  null; `reset()` then dereferences it via `data.tokens->clear()`.
  `tokens()`, `dup_tokens()` and `debug_dump()` also dereference it without
  checks. A non-null table whose `assign()` was never called silently yields
  an empty successful result.
- **Numeric scanner captures language operators**: because
  `scan_num_expr()` runs before token-table matching, `@7` and `&7` are
  scanned as octal literals (`scan_base8()` accepts prefixes `ooq@&`) and
  `$FF` as a hexadecimal literal (`scan_base16()` accepts `$`), instead of
  operator tokens followed by operands. The `0x`/`0X` table entries are also
  unreachable since numeric scanning consumes them first.
- **Wrong numeric type in `scale_value()`**: the range `32768..65565`
  (`65565` is a typo for `65535`) is assigned `i16_t` instead of `u16_t`
  (e.g. `40000` and `65536` are both typed `i16_t`).
- **Lexer reuse keeps source positions**: `lexer::reset()` assigns
  `_scanner = data.src`, but `scanner::operator=` does not reset
  `location_data.line`/`column`; the first token of a subsequent `lcc()`
  inherits the previous run's line/column.

### Secondary issues / follow-ups

- **Implicit multiplication**: `apply_if_factor_expr()` is only called for
  `type::id_t` tokens; `2π`, `2(3)` and `(a)(b)` do not produce virtual `*`.
  Every identifier adjacent to a factor is split into single characters, so
  `4foo` becomes `4 * f * o * o`.
- **Duplicate operators**: the first matching table entry wins, so prefix
  entries for `+`, `-`, `*`, `!`, `` ` `` are unreachable and the emitted
  token metadata (`t`/`s`/`op`/`m`) does not distinguish prefix from
  binary/postfix forms.
- **Performance / logging**: `scan_num_expr()` is invoked for every token and
  logs via `numbers`/`mark()`; `sync()` rescans from `begin` on every `step()`,
  producing O(N²) work and very large logs.
- **Token lifetimes**: `token_t::text` and `numbers::segment` are views into
  the source; `config().src` is non-owning and `dup_tokens()` does not
  deep-copy text.
- **`scanner::numbers` copy constructor**: `Real` (and `data`) are not copied.
- **Playground test robustness**: the lexer test accesses `tokens[1]` after
  checking the expected size without guarding the access, so a regression
  can crash the test runner instead of reporting a clean failure.
- **CMake version requirements**: `3.40` / `4.0` minimum versions are very
  high and may prevent configuration on older toolchains.

---

## Changelog and Related Projects

- Changelog: [CHANGELOG.md](CHANGELOG.md)
- Shared support library: [libsl](https://github.com/oldbitsnbytes/libsl)

---

## Author

**Serge Lussier (oldbitsnbytes)**  
GitHub: [oldbitsnbytes](https://github.com/oldbitsnbytes)

This is a personal project. Source files carry the author's copyright and
license notices.

---

## Documentation and Development Assistance

This `README.md` was written and redacted by **DeepSeek V4.1 Flash 1214 Free**
running through **OpenCode** on **Arch Linux** using the local
**`ollama.service`**.

In this project, this AI assistant serves as:

- technical documentation redactor
- technical consultant
- bug-chasing coding assistant
- tester

