#include "TerminalSession.h"

#include <QDir>
#include <QFileInfo>
#include <csignal>

bool TerminalSession::requestStop() {
    const int pid = getShellPID();
    return !active_ || (pid > 0 && kill(pid, SIGTERM) == 0);
}

TerminalSession::TerminalSession(QWidget* parent)
    : QTermWidget(0, parent) {
    // Keep the terminal display and scrollback visible after Mini Shell exits.
    setAutoClose(false);

    // QTermWidget 2.3.0 does not emit finished() with auto-close disabled.
    // Poll the shell PID so the application can still update its lifecycle state.
    sessionStateTimer_.setInterval(100);
    connect(&sessionStateTimer_, &QTimer::timeout,
            this, &TerminalSession::checkForSessionEnd);
}

void TerminalSession::checkForSessionEnd() {
    if (!active_ || getShellPID() > 0) {
        return;
    }

    sessionStateTimer_.stop();
    active_ = false;
    setEnabled(false);
    emit sessionEnded();
}

bool TerminalSession::start(const QString& executable, const QString& directory,
                            QString& error) {
    error.clear();

    if (started_) {
        error = "This terminal session has already been started.";
        return false;
    }

    const QFileInfo program(executable);
    if (!program.isFile() || !program.isExecutable()) {
        error = "Shell executable is missing or is not executable: " + executable;
        return false;
    }

    if (!QFileInfo(directory).isDir()) {
        error = "Starting directory does not exist: " + directory;
        return false;
    }

    setShellProgram(program.absoluteFilePath());
    setArgs(QStringList{});
    setWorkingDirectory(QDir(directory).absolutePath());

    started_ = true;
    active_ = true;

    // QTermWidget manages the PTY and child; no blocking wait in the GUI.
    startShellProgram();
    sessionStateTimer_.start();
    setFocus();

    // This reports a launch request, not proof that exec succeeded.
    return true;
}
