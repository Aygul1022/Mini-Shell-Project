#pragma once

#include <qtermwidget.h>
#include <QTimer>

// Embeddable terminal component: the host owns layout and visual design.
class TerminalSession : public QTermWidget {
    Q_OBJECT

public:
    explicit TerminalSession(QWidget* parent = nullptr);
    bool start(const QString& executable, const QString& directory, QString& error);
    bool isActive() const { return active_; }
    bool requestStop();

signals:
    void sessionEnded();

private slots:
    void checkForSessionEnd();

private:
    bool started_ = false;
    bool active_ = false;
    QTimer sessionStateTimer_;
};
