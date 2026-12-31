#include "terminalwidget.hpp"

#include <QApplication>
#include <QMainWindow>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    auto *terminal = new TerminalView;
    window.setCentralWidget(terminal);
    window.setWindowTitle(QStringLiteral("CPU Simulator"));
    window.resize(900, 600);

    setupBackend(&window, terminal);
    window.show();

    return app.exec();
}

