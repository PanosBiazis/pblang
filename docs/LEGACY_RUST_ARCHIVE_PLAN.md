# Legacy Rust Reference Workspace Archival Record (`legacy-rust-archive-v6.7.0`)

## Summary

Starting with **PBLang 6.8.0**, the retired legacy Rust bootstrap workspace (`crates/`, `Cargo.toml`, `Cargo.lock`) has been cleanly archived and removed from `main`. The active production host runtime is **100% Zero-Rust** (`runtime_stage3/pblang_zero_rust_vm.c`, `0` Rust symbols) and all standard library modules, compilers, and CI tools are **100% Pure PBLang (`.sapp`)**.

## Preserved Git Archive Tag

- **Annotated Tag:** `legacy-rust-archive-v6.7.0`
- **Target Commit:** `d52e9531e2ed9e94b5070b9f357bfccca26e0d19` (final v6.7.0 commit containing the full legacy Rust workspace)
- **Archived Scope:** 17 legacy crates in `crates/` (79 `.rs` files, 51,705 Rust LOC), root `Cargo.toml`, and `Cargo.lock`.

To inspect or restore the historical Rust reference workspace at any time:

```bash
git checkout legacy-rust-archive-v6.7.0 -- crates Cargo.toml Cargo.lock
# or browse without modifying working tree:
git show legacy-rust-archive-v6.7.0:Cargo.toml
```

## CI & Repository Dependency Audit

Verified prior to removal across all `.github/workflows/*.yml`, `tools/*.sapp`, `tests/*.sapp`, and documentation indexes:

1. `.github/workflows/ci.yml`: Zero `cargo` invocations, zero `crates/` dependencies.
2. `.github/workflows/source-validation.yml` (`tools/ci_source_validation.sapp`): Validates `Cargo.toml` only when present (`_is_regular_file("Cargo.toml")`).
3. `.github/workflows/vm-lab-hosted.yml`: Zero `cargo` invocations; compiles `runtime_stage3/pblang_zero_rust_vm.c` directly on Linux x86-64 and Windows x86-64.
4. `tools/ci_docs_privacy_audit.sapp`: Cross-checks `Cargo.toml` only when present; all 11 documentation index markdown links verified intact with zero broken links.
5. `sandbox-pr-check` CI gate: Untrusted pull request `.sapp` checks execute under `pblang run --sandbox` (`tools/ci_sandbox_pr_check.sapp`) to enforce strict capability isolation.
