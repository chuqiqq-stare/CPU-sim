#include <QApplication>
#include <QLabel>
#include <QMainWindow>

int main(int argc, char* argv[]){
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("CPU 调度模拟器");
    window.resize(720, 480);
    window.setCentralWidget(new QLabel("Qt Widgets 前端框架已启动", &window));
    window.show();

    return app.exec();
}
