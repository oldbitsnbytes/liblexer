# Changelog

All notable changes to **liblexer** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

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
