
#include "MainWindow.h"
#include "session/TerminalSession.h"

#include <qtermwidget.h>

#include <QAction>
#include <QCloseEvent>
#include <QFont>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      session_(new TerminalSession(this))
{
    setWindowTitle("Linux Mini-Shell");
    resize(960, 640);

    // Embed the terminal in the main window.
    setCentralWidget(session_);
    session_->setHistorySize(1000);
    session_->setColorScheme("WhiteOnBlack");
    session_->setTerminalFont(QFont("Monospace", 12));

    statusBar()->showMessage("Terminal is ready.");

    // Add a menu for terminal clipboard operations.
    QMenu *editMenu = menuBar()->addMenu("&Edit");

    QAction *copyAction = editMenu->addAction("Copy");
    copyAction->setShortcut(QKeySequence("Ctrl+Shift+C"));

    copyAction->setShortcutContext(Qt::ApplicationShortcut);

    connect(copyAction, &QAction::triggered,
            session_,
            &QTermWidget::copyClipboard);

    QAction *pasteAction = editMenu->addAction("Paste");
    pasteAction->setShortcuts({
        QKeySequence("Ctrl+Shift+V"),
        QKeySequence("Ctrl+V")
    });
    pasteAction->setShortcutContext(Qt::ApplicationShortcut);

    connect(pasteAction, &QAction::triggered,
            session_,
            &QTermWidget::pasteClipboard);

    // Handle shell session termination.
    connect(session_, &TerminalSession::sessionEnded,
        this, [this]() {
            statusBar()->showMessage("Shell session ended.");
            if (closePending_) close();
        });

}

bool MainWindow::startSession(
    const QString &shellPath,
    const QString &initialDirectory,
    QString &error)
{
    if (!session_->start(shellPath, initialDirectory, error)) {
        return false;
    }

    statusBar()->showMessage("Session launch requested.");
    return true;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (session_ && session_->isActive()) {
        if (closePending_) {
            event->ignore();
            return;
        }
        auto answer = QMessageBox::question(
            this,
            "Active Session",
            "Stop the shell and all its jobs, then close?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No
        );

        if (!session_->isActive()) {
            QMainWindow::closeEvent(event);
            return;
        }
        if (answer == QMessageBox::Yes) {
            closePending_ = session_->requestStop();
            statusBar()->showMessage(closePending_ ? "Stopping session..." : "Could not stop session.");
        }
        event->ignore();
        return;
    }

    QMainWindow::closeEvent(event);
}
