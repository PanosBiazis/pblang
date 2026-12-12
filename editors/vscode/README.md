# PBLang VS Code Extension (`5.21.0`)

Official Visual Studio Code language support for **[PBLang](https://github.com/PanosBiazis/pblang)** (`.sapp` / `.sap` files).

## Features

- **Full Syntax Highlighting (`v5.21.0` TextMate Grammar)**:
  - All `49+` PBLang keywords (`if`, `elif`, `else`, `while`, `for`, `break`, `continue`, `return`, `fn`, `let`, `const`, `pub`, `import`, `export`, `class`, `struct`, `enum`, `trait`, `impl`, `type`, `as`, `match`, `case`, `try`, `catch`, `throw`, `defer`, `async`, `await`, `spawn`, `map`, `set`, `self`, `super`, `extends`, `new`, `static`, `unsafe`, `requires`, `ensures`, `assert`, `print`, `println`, `nil`, `true`, `false`, `and`, `or`, `not`, `in`, `is`)
  - Decorators (`@nogc`, `@gpu`, `@constant_time`, `@zeroize`, `@region`, `@polyglot`, `@math`, `@wolfram`, `@simd`)
  - Line (`//`) and block (`/* ... */`) comments with auto-closing pairs
  - Hex (`0x...`), binary (`0b...`), decimal, and scientific (`1.5e-3`) numeric literals
  - Flagship builtin scopes (`f64buf_*`, `bitnet_*`, `ffi_*`, `map_*`, `str_*`, `fs_*`, `array_*`, `bytes_*`, `num_*`, `json_*`, `hpc_*`)
- **Code Snippets (`snippets/pblang.json`)**:
  - `fn`, `map`, `try`, `import-easy`, `import-df`, `import-gov`, `import-dt`, and `test-suite`
- **Multi-File Workspace LSP (`JSON-RPC 2.0`)**:
  - Code completion, hover docs, cross-file go-to-definition, workspace rename/references, signatureHelp (`requires`/`ensures`), inlay hints (`9D` SI/EUR units & SQL placeholders), formatting, and live diagnostics
- **Commands (Shell-Escaped Terminal Execution)**:
  - `PBLang: Run Current File` (`pblang.run`) — runs `pblang run`
  - `PBLang: Check Current File` (`pblang.check`) — runs `pblang check`
  - `PBLang: Lint Current File` (`pblang.lint`) — runs `pblang lint`
  - `PBLang: Format Document` (`pblang.format`) — formats via LSP
  - `PBLang: Generate Markdown Documentation` (`pblang.doc`) — runs `pblang doc`
  - `PBLang: Open Interactive REPL` (`pblang.repl`) — launches `pblang repl`
  - `PBLang: Run Hardware & Runtime Diagnostics` (`pblang.doctor`) — runs `pblang doctor --json`
  - `PBLang: Run Quick SIMD/BitNet Speed Benchmark` (`pblang.perf`) — runs `tools/pbperf.sapp -- bench --quick`
  - `PBLang: Open Human-First Flow Guide` (`pblang.flow`) — runs `tools/pbflow.sapp -- guide`
  - `PBLang: Generate Line & Branch Coverage Report` (`pblang.testCoverage`)
  - `PBLang: Fuzz Current File` (`pblang.fuzzCurrentFile`)

## Requirements

- `pblang` `5.21.0` binary on your `PATH` (or configure `pblang.serverPath` in settings)
- Visual Studio Code `1.75.0` or later

## Installation

### From Source

1. Clone the [PBLang repository](https://github.com/PanosBiazis/pblang)
2. Navigate to `editors/vscode/`
3. Run `npm install`
4. Run `npm run compile`
5. Open VS Code and press `F5` to launch the extension development host

### From VSIX

```bash
code --install-extension pblang-5.21.0.vsix
```

## Configuration

| Setting | Default | Description |
| :--- | :--- | :--- |
| `pblang.serverPath` | `"pblang"` | Executable path for the `pblang` runtime, DAP debugger, and LSP server |
| `pblang.strictMode` | `true` | Enable strict gradual type checking and 9D SI/Currency dimensional analysis |
| `pblang.verifyContracts` | `true` | Prove or refute `requires`/`ensures` contracts at compile time |
| `pblang.strictSql` | `false` | Reject unbounded SQL `DELETE`/`UPDATE` statements without `WHERE` |
| `pblang.lsp.inlayHints` | `true` | Show inferred 9D SI/EUR units, parameter names, and SQL placeholders inline |
| `pblang.lsp.useWorkspaceServerV42` | `true` | Use the pure-PBLang multi-file Workspace LSP server |

## Language Server

The extension launches the pure-PBLang Workspace LSP (or `pblang lsp` fallback) over `stdio`.
See [docs/lsp.md](../../docs/lsp.md) for protocol details.
