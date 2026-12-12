# PBLang Runnable Examples & Demos (`examples/`)

This directory contains runnable `.sapp` programs demonstrating the capabilities of **PBLang `5.21.0`**, from Zero-Rust hardened systems programming, human-first `stdlib/easy.sapp` workflows, DataFrame/SQL-Lite analytics, Multi-Core Resource Governance, capability sandboxing, and post-quantum security to WCAG AAA visual design & native desktop/web/mobile UI apps, BitNet/ONNX AI inference, quantum statevector simulation, and `8/16/32/64-bit` embedded hardware targets.

---

## Quick Run

```bash
# Run human-first flow, design studio & hardware-peak speed demos:
pblang run tools/pbflow.sapp -- guide
pblang run tools/pbdesign.sapp -- preview obsidian_glass --mode tui
pblang run tools/pbperf.sapp -- bench --quick

# Run security & taint analysis examples:
pblang run examples/security_analysis_basic.sapp --allow-all
pblang run examples/security_config_redaction.sapp --allow-all
pblang run examples/security_transport_guard.sapp --allow-all

# Export the Sovereign Studio dashboard HTML:
pblang studio --export-html /tmp/pblang_studio.html
```

---

## Featured Categories

| Category | Key Examples | What It Demonstrates |
| :--- | :--- | :--- |
| **1. Tutorials & Fundamentals** | `hello_world/`, `tutorial_cli/`, `tutorial_data_science/`, `tutorial_http/`, `tutorial_concurrency/`, `tutorial_machine_learning/`, `tutorial_memory_safety/`, `tutorial_web_app/`, `language_fundamentals_workbook/` | Guided end-to-end `.sapp` walkthroughs covering CLI apps, DataFrames/CSV, HTTP servers, async pools, ML, memory safety, and web apps. |
| **2. Security, Privacy & Sandbox** | `security_analysis_basic.sapp`, `security_config_redaction.sapp`, `security_transport_guard.sapp`, `bounded_process/`, `secure_archive/`, `transport_security.sapp` | Static AST taint analysis, `[REDACTED]` secret scrubbing, carrier-independent TLS/USB transport guard, sandboxed archives, and bounded Linux child process supervision (`execve`). |
| **3. Desktop, Web & Mobile UI** | `modern_ui_demo/`, `one_line_apps/`, `declarative_browser/`, `crud_website/`, `android_dev_example/`, `gui_dashboard/`, `web_ide/` | Single declarative view tree (`stdlib:modern_ui.sapp` & `stdlib:ui/sovereign_design_system.sapp`) rendered to Desktop (`X11` / `Win32 GDI`), hardened Web (`A+ CSP`), Android `APK`, and `NO_COLOR`/`COLUMNS`-aware TUI. |
| **4. Native Compilation & Cross-Target** | `demos/arm64/`, `demos/wasm/`, `cross_target_artifacts/`, `compiler_batch/`, `portable_wasm_workbench/`, `self_host_demo/` | Native `x86-64 ELF64`, Windows `PE32+`, `ARM64 ELF64`, WebAssembly (`fib.wasm`), Stage-4 Zero-C self-hosting, and hosted `C99` transpilation. |
| **5. AI, BitNet, ONNX & Streaming** | `ai_chat_toolcall/`, `ai_plugin_minimal/`, `ai_turn_budget/`, `llm_low_memory_streaming.sapp`, `llm_streaming_lifecycle.sapp`, `perceptron_logic_gates/` | Low-memory LLM streaming, deterministic CPU ONNX inference (`stdlib:onnx.sapp`), tool-calling workflows, and bounded agent turn budgets. |
| **6. Data, SQL, Cache & Concurrency** | `data_store/`, `cdn_cache/`, `db_owned.sapp`, `sql_predicate.sapp`, `sql_schema_lab/`, `async_pool/`, `thread_pool/`, `concurrent_tasks/`, `bend_style_parallel/` | Columnar DataFrames & SQL predicates, native SQLite/Redis stores, regional CDN caching, multi-core worker pools, and deterministic `defer` cleanup. |
| **7. Quantum, Science & Embedded HW** | `quantum_bb84/`, `quantum_circuit_lab/`, `quantum_ai/`, `embedded_blink/`, `embedded_circuit/`, `embedded_inspector/`, `uno_r4_led_studio/`, `embedded_control_center/`, `physics_motion_lab/` | Quantum BB84 & circuits, physics/unit labs, ATmega328P AVR8 Intel HEX emission, Arduino Uno R4 WiFi LED matrix studio, and deterministic register-level hardware simulation. |
| **8. Polyglot & Showcase Runners** | `polyglot_demo/`, `polyglot_full/`, `latest_polyglot.sapp`, `chat_ideas_omni_showcase.sapp`, `historical_4sources_ideas_engine.sapp` | Embedded Omni-Polyglot execution, lazy-idle module loading, UI theme showcases, and synthetic architecture catalog inspection. |
