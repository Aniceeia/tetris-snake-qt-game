#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  s21::MainWindow window;
  window.setWindowTitle("Brick Game");
  window.show();

  return app.exec();
}
