#include "TerminalSession.h"
#include <QApplication>
#include <QDir>
#include <QTimer>
#include <QTemporaryFile>
#include <iostream>

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    if (argc != 2) return 2;
    TerminalSession terminal;
    terminal.resize(800, 500); terminal.show();
    QString output, error;
    QTemporaryFile nonExecutable;
    if (!nonExecutable.open()) return 1;
    if (terminal.start("/missing/minishell-test-program", QDir::currentPath(), error) || error.isEmpty()) return 1;
    if (terminal.start(nonExecutable.fileName(), QDir::currentPath(), error) || error.isEmpty()) return 1;
    if (terminal.start(QString::fromLocal8Bit(argv[1]), "/missing/minishell-directory", error) || error.isEmpty()) return 1;
    bool sent = false, stopped = false;
    QObject::connect(&terminal, &QTermWidget::receivedData, &terminal, [&](const QString& text) {
        output += text;
        if (!sent && output.contains("mini-shell> ")) {
            sent = true;
            terminal.sendText("cd /tmp\npwd\nsleep 30\n");
            QTimer::singleShot(500, &terminal, [&] { stopped = terminal.requestStop(); });
        }
    });
    QObject::connect(&terminal, &TerminalSession::sessionEnded, &app, [&] {
        bool ok = sent && stopped && output.contains("/tmp") && !terminal.isActive();
        std::cout << (ok ? "GUI session test passed\n" : "GUI session test failed\n");
        app.exit(ok ? 0 : 1);
    });
    QTimer::singleShot(8000, &app, [&] { terminal.requestStop(); app.exit(1); });
    QTimer::singleShot(0, &terminal, [&] {
        if (!terminal.start(QString::fromLocal8Bit(argv[1]), QDir::currentPath(), error)) { app.exit(1); return; }
        if (terminal.start(QString::fromLocal8Bit(argv[1]), QDir::currentPath(), error)) app.exit(1);
    });
    return app.exec();
}
