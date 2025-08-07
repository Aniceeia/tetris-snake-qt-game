#ifndef CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_UI_GAMEWIN_H
#define CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_UI_GAMEWIN_H

#include <QGraphicsView>

class Ui_GameWindow {
 public:
  QGraphicsView *graphics_view;

  void setupUi(QWidget *game_window) {
    // Создаём виджет QGraphicsView как дочерний объект
    graphics_view = new QGraphicsView(game_window);
    graphics_view->setGeometry(10, 10, 400,
                               800);  // Устанавливаем позицию и размер
  }

  void retranslateUi(QWidget *game_window) {
    game_window->setWindowTitle(QObject::tr("Game Window"));
  }
};

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_UI_GAMEWIN_H
