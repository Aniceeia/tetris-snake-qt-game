#ifndef CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_MAINWINDOW_H
#define CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_MAINWINDOW_H

#include <QKeyEvent>
#include <QMainWindow>
#include <QPainter>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QtWidgets>
#include <fstream>
#include <vector>

#include "../../../brick_game/snake/snakeController.h"
#include "ui_mainwindow.h"

extern "C" {
#include "../../../brick_game/api/library_specifications.h"
#include "../../../brick_game/tetris/backend.h"
}

namespace Ui {
class MainWindow;
}
namespace s21 {
class FileReadWrite {
 public:
  void ReadHightScore(GameInfo_t *game_pointer_, std::string filename) {
    std::ifstream File(filename, std::ios_base::binary);
    if (File) {
      File.read(reinterpret_cast<char *>(&(game_pointer_->high_score)),
                sizeof(game_pointer_->high_score));
      File.close();
    }
  }
  void WriteHightScore(GameInfo_t *game_pointer_, std::string filename) {
    std::ofstream File(filename, std::ios_base::binary);
    if (File) {
      File.write(reinterpret_cast<const char *>(&(game_pointer_->high_score)),
                 sizeof(game_pointer_->high_score));
      File.close();
    }
  }
};

class TetrisWidget : public QWidget {
  Q_OBJECT

 public:
  explicit TetrisWidget(QWidget *parent);

  ~TetrisWidget() override {
    if (game_pointer_) {
      remove_matrix(game_pointer_->field, HEIGHT);
    }
    if (block_pointer_) {
      remove_block(block_pointer_);
    }
  }
  Block_t *GetBlock() { return (block_pointer_) ? block_pointer_ : nullptr; }
  GameInfo_t *GetGameInfo() {
    return (game_pointer_) ? game_pointer_ : nullptr;
  }
  int GetPixel() { return pixel; }

 protected:
  void showEvent(QShowEvent *) override { setFocus(); }
  void paintEvent(QPaintEvent *) override;
  void keyPressEvent(QKeyEvent *event) override;

 signals:
  void updateInfo(GameInfo_t *game_pointer_);
  void GameOverWidget();

 private slots:
  void GameLoop();

 private:
  FileReadWrite *file_;
  const std::string tetris_filename_ = "desktop/tetris_high.txt";
  QTimer *timer_;
  UserAction_t *action_pointer_;
  GameInfo_t *game_pointer_;
  Block_t *block_pointer_;
  bool is_running_ = true;
  const int pixel = 35;
};

class NextFigureTetris : public QWidget {
  Q_OBJECT
 public:
  explicit NextFigureTetris(TetrisWidget *tetris_widget,
                            QWidget *parent = nullptr)
      : QWidget(parent),
        block_pointer(tetris_widget->GetBlock()),
        pixel(tetris_widget->GetPixel()) {}
  ~NextFigureTetris() {}

 protected:
  void paintEvent(QPaintEvent *) override;

 private:
  const Block_t *block_pointer;
  const int pixel;
};

class InfoTetris : public QWidget {
  Q_OBJECT
 public:
  explicit InfoTetris(TetrisWidget *tetris_widget, QWidget *parent = nullptr);
  ~InfoTetris() {}
  void updateInfo(GameInfo_t *game_pointer_) {
    high_score_label_->setText(
        QString("High Score: %1").arg(game_pointer_->high_score));
    score_label_->setText(QString("Score: %1").arg(game_pointer_->score));
    level_label_->setText(QString("Level: %1").arg(game_pointer_->level));
    update();
  }

 private:
  GameInfo_t *game_pointer_;
  QLabel *high_score_label_;
  QLabel *score_label_;
  QLabel *level_label_;
};

class SnakeWidget : public QWidget {
  Q_OBJECT
 public:
  explicit SnakeWidget(QWidget *parent);
  ~SnakeWidget() {
    delete controller_;
    delete timer_;
  }

 signals:
  void UpdateInfo(GameInfo_t *game_pointer_);
  void GameOverWidget();

 protected:
  void showEvent(QShowEvent *) override { setFocus(); }
  void paintEvent(QPaintEvent *) override;
  void keyPressEvent(QKeyEvent *event) override;

 private slots:
  void GameLoop();

 private:
  FileReadWrite *file_;
  const std::string snake_filename_ = "desktop/snake_high.txt";
  UserAction_t *action_pointer_;
  GameInfo_t *game_pointer_;
  s21::Controller *controller_;
  QTimer *timer_;
  const int pixel = 35;
};

class InfoSnake : public QWidget {
  Q_OBJECT
 public:
  explicit InfoSnake(QWidget *parent);

  void UpdateInfo(GameInfo_t *game_pointer_) {
    high_score_label_->setText(
        QString("High Score: %1").arg(game_pointer_->high_score));
    score_label_->setText(QString("Score: %1").arg(game_pointer_->score));
    level_label_->setText(QString("Level: %1").arg(game_pointer_->level));
    update();
  }

 private:
  QLabel *high_score_label_;
  QLabel *score_label_;
  QLabel *level_label_;
};

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() { delete ui_; }
 private slots:
  void SnakeClicked();
  void TetrisClicked();
  void GameOverWidget() {
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (button == ui_->pushButton_4) {
      close();
    }
  }
  void SetCurrentWidget() {
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (button == ui_->pushButton) {
      stackedWidget->setCurrentIndex(0);
    } else if (button == ui_->pushButton_2) {
      stackedWidget->setCurrentIndex(1);
    } else if (button == ui_->pushButton_3) {
      QApplication::quit();
    }
  }

 private:
  Ui::MainWindow *ui_;
  TetrisWidget *tetris_widget_;
  InfoTetris *info_tetris_;
  NextFigureTetris *next_figure_tetris_;
  QStackedWidget *stackedWidget;
  InfoSnake *info_snake_;
  SnakeWidget *snake_widget_;
};

}  // namespace s21
#endif  // CPP3_BRICKGAME_V2_0_1_SRC_GUI_DESKTOP_SOURCES_MAINWINDOW_H
