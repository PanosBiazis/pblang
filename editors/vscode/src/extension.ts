// PBLang VS Code Extension v5.21.0
// Connects VS Code to the pure-PBLang Multi-File Workspace LSP (JSON-RPC 2.0 LSP 3.17)
// with cross-file go-to-definition, workspace rename & references, signatureHelp with
// requires/ensures contracts, 9D SI/Currency & SQL/exhaustive inlayHints, strict linting,
// hardware diagnostics, speed benchmarks, flow guide, coverage reporting, and fuzzing.

import * as fs from 'fs';
import * as path from 'path';
import * as vscode from 'vscode';
import {
    LanguageClient,
    LanguageClientOptions,
    ServerOptions,
    TransportKind,
} from 'vscode-languageclient/node';

let client: LanguageClient | undefined;

/**
 * Safely double-quote a path or executable string for terminal invocation,
 * escaping backslashes, double quotes, dollar signs, and backticks to prevent
 * shell injection or expansion hazards on user file paths or serverPath.
 */
function shellQuote(value: string): string {
    const escaped = value
        .replace(/\\/g, '\\\\')
        .replace(/"/g, '\\"')
        .replace(/\$/g, '\\$')
        .replace(/`/g, '\\`');
    return `"${escaped}"`;
}

function resolveWorkspaceScript(scriptRelPath: string): string | undefined {
    const folders = vscode.workspace.workspaceFolders;
    if (folders) {
        for (const folder of folders) {
            const candidate = path.join(folder.uri.fsPath, scriptRelPath);
            if (fs.existsSync(candidate)) {
                return candidate;
            }
        }
    }
    return undefined;
}

export function activate(context: vscode.ExtensionContext): void {
    const config = vscode.workspace.getConfiguration('pblang');
    const serverPath: string = config.get<string>('serverPath') || 'pblang';
    const strictMode: boolean = config.get<boolean>('strictMode', true);
    const verifyContracts: boolean = config.get<boolean>('verifyContracts', true);
    const strictSql: boolean = config.get<boolean>('strictSql', false);
    const inlayHintsEnabled: boolean = config.get<boolean>('lsp.inlayHints', true);
    const useWorkspaceV42: boolean = config.get<boolean>('lsp.useWorkspaceServerV42', true);

    const workspaceLspScript = useWorkspaceV42
        ? resolveWorkspaceScript(path.join('stdlib', 'devtools', 'workspace_lsp_v42.sapp'))
        : undefined;

    const lspArgs: string[] = workspaceLspScript
        ? ['run', workspaceLspScript, '--allow-all', '--', '--lsp-v42-stdio']
        : ['lsp', strictMode ? '--strict' : '--no-strict'];

    const serverOptions: ServerOptions = {
        run: {
            command: serverPath,
            args: lspArgs,
            transport: TransportKind.stdio,
        },
        debug: {
            command: serverPath,
            args: lspArgs,
            transport: TransportKind.stdio,
        },
    };

    const clientOptions: LanguageClientOptions = {
        documentSelector: [
            { scheme: 'file', language: 'pblang' },
            { scheme: 'untitled', language: 'pblang' },
        ],
        initializationOptions: {
            strict: strictMode,
            strictSql,
            verifyContracts,
            inlayHints: inlayHintsEnabled,
        },
        synchronize: {
            configurationSection: 'pblang',
            fileEvents: vscode.workspace.createFileSystemWatcher('**/*.{sapp,sap}'),
        },
        middleware: {
            provideHover: async (document, position, token, next) => {
                const hover = await next(document, position, token);
                if (hover && hover.contents) {
                    return hover;
                }
                return undefined;
            },
            provideCodeActions: async (document, range, codeActionContext, token, next) => {
                const actions = await next(document, range, codeActionContext, token);
                return actions ?? [];
            },
            provideDocumentFormattingEdits: async (document, options, token, next) => {
                const edits = await next(document, options, token);
                return edits ?? [];
            },
            provideInlayHints: async (document, viewPort, token, next) => {
                const liveCfg = vscode.workspace.getConfiguration('pblang');
                if (!liveCfg.get<boolean>('lsp.inlayHints', true)) {
                    return [];
                }
                const hints = await next(document, viewPort, token);
                return hints ?? [];
            },
            provideSignatureHelp: async (document, position, sigContext, token, next) => {
                return next(document, position, sigContext, token);
            },
            provideRenameEdits: async (document, position, newName, token, next) => {
                return next(document, position, newName, token);
            },
            provideReferences: async (document, position, refContext, token, next) => {
                const refs = await next(document, position, refContext, token);
                return refs ?? [];
            },
        },
    };

    client = new LanguageClient(
        'pblang',
        'PBLang 5.21.0 Workspace Language Server',
        serverOptions,
        clientOptions
    );

    const statusBar = vscode.window.createStatusBarItem(vscode.StatusBarAlignment.Right, 100);
    statusBar.text = '$(verified) PBLang 5.21 LSP+SQL+SI';
    statusBar.tooltip =
        'PBLang 5.21.0 Workspace LSP: Multi-File Refactoring, Algebraic/Trait/SQL Verifier, 9D SI/EUR Units & CAD Contracts';
    statusBar.command = 'pblang.check';
    statusBar.show();
    context.subscriptions.push(statusBar);

    const quotedServer = shellQuote(serverPath);

    // Command: Run current file
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.run', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const terminal = vscode.window.createTerminal('PBLang Run');
            terminal.show();
            terminal.sendText(`${quotedServer} run ${shellQuote(filePath)}`);
        })
    );

    // Command: Static + SI + Contract + SQL Check current file
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.check', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const strictFlag = strictMode ? '--strict ' : '';
            const terminal = vscode.window.createTerminal('PBLang Check');
            terminal.show();
            terminal.sendText(`${quotedServer} check ${strictFlag}${shellQuote(filePath)}`);
        })
    );

    // Command: Strict Pure-PBLang Linter (tools/pblint.sapp)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.lint', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const terminal = vscode.window.createTerminal('PBLang Lint');
            terminal.show();
            terminal.sendText(`${quotedServer} lint ${shellQuote(filePath)}`);
        })
    );

    // Command: Format current document via LSP formatting provider
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.format', async () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            await vscode.commands.executeCommand('editor.action.formatDocument');
        })
    );

    // Command: Generate Markdown documentation for current file
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.doc', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const terminal = vscode.window.createTerminal('PBLang Docgen');
            terminal.show();
            terminal.sendText(`${quotedServer} doc ${shellQuote(filePath)}`);
        })
    );

    // Command: Open Interactive PBLang REPL
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.repl', () => {
            const terminal = vscode.window.createTerminal('PBLang 5.21 REPL');
            terminal.show();
            terminal.sendText(`${quotedServer} repl`);
        })
    );

    // Command: Pure-PBLang Runtime & Hardware Diagnostics (pbdoctor)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.doctor', () => {
            const terminal = vscode.window.createTerminal('PBLang Doctor');
            terminal.show();
            terminal.sendText(`${quotedServer} doctor --json`);
        })
    );

    // Command: Hardware-Near-Peak Speed Profiler (tools/pbperf.sapp)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.perf', () => {
            const perfScript =
                resolveWorkspaceScript(path.join('tools', 'pbperf.sapp')) || 'tools/pbperf.sapp';
            const terminal = vscode.window.createTerminal('PBLang Perf');
            terminal.show();
            terminal.sendText(`${quotedServer} run ${shellQuote(perfScript)} -- bench --quick`);
        })
    );

    // Command: Human-First Flow Guide (tools/pbflow.sapp)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.flow', () => {
            const flowScript =
                resolveWorkspaceScript(path.join('tools', 'pbflow.sapp')) || 'tools/pbflow.sapp';
            const terminal = vscode.window.createTerminal('PBLang Flow');
            terminal.show();
            terminal.sendText(`${quotedServer} run ${shellQuote(flowScript)} -- guide`);
        })
    );

    // Command: Generate Line & Branch Coverage Report (Pure PBLang DevTools)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.testCoverage', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const covScript =
                resolveWorkspaceScript(path.join('stdlib', 'devtools', 'coverage_and_fuzzer.sapp')) ||
                'stdlib/devtools/coverage_and_fuzzer.sapp';
            const terminal = vscode.window.createTerminal('PBLang Coverage');
            terminal.show();
            terminal.sendText(
                `${quotedServer} run ${shellQuote(covScript)} --allow-all -- --coverage-cli ${shellQuote(filePath)}`
            );
        })
    );

    // Command: Fuzz Current File with Coverage-Guided Shrinking (Pure PBLang DevTools)
    context.subscriptions.push(
        vscode.commands.registerCommand('pblang.fuzzCurrentFile', () => {
            const editor = vscode.window.activeTextEditor;
            if (!editor) {
                vscode.window.showErrorMessage('No active PBLang editor');
                return;
            }
            const filePath = editor.document.uri.fsPath;
            const fuzzScript =
                resolveWorkspaceScript(path.join('stdlib', 'devtools', 'coverage_and_fuzzer.sapp')) ||
                'stdlib/devtools/coverage_and_fuzzer.sapp';
            const terminal = vscode.window.createTerminal('PBLang Fuzzer');
            terminal.show();
            terminal.sendText(
                `${quotedServer} run ${shellQuote(fuzzScript)} --allow-all -- --fuzz-cli ${shellQuote(filePath)}`
            );
        })
    );

    client.start();
}

export function deactivate(): Thenable<void> | undefined {
    if (!client) {
        return undefined;
    }
    return client.stop();
}
