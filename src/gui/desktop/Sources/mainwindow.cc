#include "mainwindow.h"

/**
 * @brief Initializes a TetrisWidget with a given parent.
 *
 * This function initializes the TetrisWidget with a given parent and sets up
 * the game_pointer_ state. It initializes the game_pointer_ field and the
 * current block_pointer_ with default values, and sets the action to start the
 * game_pointer_. It also sets up a QTimer to call the GameLoop function at the
 * specified speed.
 */
s21::TetrisWidget::TetrisWidget(QWidget *parent)
    : QWidget(parent),
      action_pointer_(new UserAction_t),
      game_pointer_(new GameInfo_t),
      block_pointer_(new Block_t) {
  *game_pointer_ = {0, 0, 0, 0, 0, 200, 0};
  *block_pointer_ = {0, 0, {0, 0}, 0, 0};
  *action_pointer_ = Start;
  start(game_pointer_, block_pointer_);
  timer_ = new QTimer(this);
  connect(timer_, &QTimer::timeout, this, &TetrisWidget::GameLoop);
  timer_->start(game_pointer_->speed);
  is_running_ = true;
  setFocusPolicy(Qt::StrongFocus);
}

/**
 * @brief Handles the paint event to render the current game_pointer_ state.
 *
 * This function uses QPainter to draw the game_pointer_ field and the current
 * block_pointer_ on the widget. It iterates over the game_pointer_ field grid
 * and fills pixels where the field is occupied. For the current block_pointer_,
 * it checks the block_pointer_ type and fills the corresponding pixels with the
 * designated color.
 *
 * @param event A QPaintEvent that provides parameters for the paint event.
 */

void s21::TetrisWidget::paintEvent(QPaintEvent *) {
  QPainter painter(this);
  for (int i = 0; i < HEIGHT; ++i) {
    for (int j = 0; j < WIDTH; ++j) {
      if (game_pointer_->field[i][j] != 0) {
        painter.fillRect(j * pixel, i * pixel, pixel, pixel, Qt::darkGray);
      }
    }
  }
  for (int i = 0; i < block_pointer_->size; ++i) {
    for (int j = 0; j < block_pointer_->size; ++j) {
      if (block_pointer_->block[i][j] != 0) {
        int x = block_pointer_->place.x + j;
        int y = block_pointer_->place.y + i;
        if (block_pointer_->type == I)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::color0);
        if (block_pointer_->type == O)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkCyan);
        if (block_pointer_->type == T)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::magenta);
        if (block_pointer_->type == R)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::yellow);
        if (block_pointer_->type == L)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkYellow);
        if (block_pointer_->type == Z)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkGreen);
        if (block_pointer_->type == S)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::gray);
      }
    }
  }
}

/**
 * @brief Constructs an InfoTetris widget to display Tetris game information.
 *
 * This constructor initializes an InfoTetris widget, which is responsible for
 * displaying the current high score, score, and level of a Tetris game. It sets
 * up labels to show these values and arranges them in a vertical layout. The
 * game information is retrieved from the associated TetrisWidget.
 *
 * @param tetris_widget Pointer to the TetrisWidget instance from which the
 * game information is obtained.
 * @param parent The parent widget of the InfoTetris widget.
 */

s21::InfoTetris::InfoTetris(TetrisWidget *tetris_widget, QWidget *parent)
    : QWidget(parent), game_pointer_(tetris_widget->GetGameInfo()) {
  high_score_label_ = new QLabel("High Score: 0", this);
  score_label_ = new QLabel("Score: 0", this);
  level_label_ = new QLabel("Level: 0", this);
  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->addWidget(high_score_label_);
  layout->addWidget(score_label_);
  layout->addWidget(level_label_);
  setLayout(layout);
}

/**
 * @brief Handles key press events to control the game_pointer_.
 *
 * This function interprets key presses to perform game_pointer_ actions.
 * When a relevant key is pressed, the corresponding action is
 * updated in the UserAction_t structure, and the game_pointer_ state
 * changes accordingly. The function supports movement keys,
 * a key for pausing the game_pointer_, and a key for terminating the
 * game_pointer_. It also updates the game_pointer_ state and triggers a repaint
 * of the widget.
 *
 * @param event A QKeyEvent object that contains details of the key press event.
 */

void s21::TetrisWidget::keyPressEvent(QKeyEvent *event) {
  if (is_running_) {
    switch (event->key()) {
      case Qt::Key_Left:
        *action_pointer_ = Left;
        break;
      case Qt::Key_Right:
        *action_pointer_ = Right;
        break;
      case Qt::Key_Down:
        *action_pointer_ = Down;
        break;
      case Qt::Key_Space:
        *action_pointer_ = Action;
        break;
      case Qt::Key_F8:
        *action_pointer_ = Pause;
        break;
      case Qt::Key_Escape:
        *action_pointer_ = Terminate;
        break;
      default:
        *action_pointer_ = Start;
    }
    is_running_ = change_state(block_pointer_, game_pointer_, action_pointer_);
    update();
  }
}
/**
 * @brief Timer callback to update the game_pointer_ state.
 *
 * Reads current high score from file_, moves the block_pointer_ down if
 * the game_pointer_ is not paused, checks if the game_pointer_ is over and if
 * so sets the game_pointer_ state to not running and writes the high score to
 * file_. Otherwise updates the interface with current game_pointer_ state.
 */

void s21::TetrisWidget::GameLoop() {
  file_->ReadHightScore(game_pointer_, tetris_filename_);
  if (!is_over(game_pointer_)) {
    if (!game_pointer_->pause && is_running_)
      move_down(block_pointer_, game_pointer_);
    emit updateInfo(game_pointer_);
    update();
  } else {
    is_running_ = false;
    file_->WriteHightScore(game_pointer_, tetris_filename_);
    emit GameOverWidget();
  }
}

/**
 * @brief Handles the paint event to render the next block_pointer_.
 *
 * This function uses QPainter to draw the next block_pointer_ on the widget.
 * It iterates over the next block_pointer_ grid and fills pixels where the
 * block_pointer_ is occupied. The function supports different block_pointer_
 * types and paints the corresponding pixels with the designated color.
 */
void s21::NextFigureTetris::paintEvent(QPaintEvent *) {
  QPainter painter(this);
  size_t size = 0;
  int nextBlock[4][4] = {{0}};
  if (block_pointer->next == I) {
    size = 4;
    nextBlock[1][0] = nextBlock[1][1] = nextBlock[1][2] = nextBlock[1][3] = 1;
  } else if (block_pointer->next == O) {
    size = 2;
    nextBlock[0][0] = nextBlock[0][1] = nextBlock[1][0] = nextBlock[1][1] = 1;
  } else if (block_pointer->next == T) {
    size = 3;
    nextBlock[0][0] = nextBlock[0][1] = nextBlock[0][2] = nextBlock[1][1] = 1;
  } else if (block_pointer->next == R) {
    size = 3;
    nextBlock[0][0] = nextBlock[1][0] = nextBlock[1][1] = nextBlock[1][2] = 1;
  } else if (block_pointer->next == L) {
    size = 3;
    nextBlock[0][2] = nextBlock[1][0] = nextBlock[1][1] = nextBlock[1][2] = 1;
  } else if (block_pointer->next == Z) {
    size = 3;
    nextBlock[0][0] = nextBlock[0][1] = nextBlock[1][1] = nextBlock[1][2] = 1;
  } else if (block_pointer->next == S) {
    size = 3;
    nextBlock[1][0] = nextBlock[1][1] = nextBlock[0][1] = nextBlock[0][2] = 1;
  }
  for (size_t i = 0; i < size; ++i) {
    for (size_t j = 0; j < size; ++j) {
      if (nextBlock[i][j] != 0) {
        int x = j;
        int y = i;
        if (block_pointer->next == I)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::color0);
        if (block_pointer->next == O)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkCyan);
        if (block_pointer->next == T)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::magenta);
        if (block_pointer->next == R)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::yellow);
        if (block_pointer->next == L)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkYellow);
        if (block_pointer->next == Z)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::darkGreen);
        if (block_pointer->next == S)
          painter.fillRect(x * pixel, y * pixel, pixel, pixel, Qt::gray);
      }
    }
  }
  update();
}

/**
 * @brief Constructs a SnakeWidget with a given parent.
 *
 * This function initializes a SnakeWidget with a given parent and sets up the
 * game_pointer_ state. It initializes the game_pointer_ field with the default
 * values, and sets the action to start the game_pointer_. It also sets up a
 * QTimer to call the GameLoop function at the specified speed.
 *
 * @param parent The parent of the SnakeWidget.
 */
s21::SnakeWidget::SnakeWidget(QWidget *parent)
    : QWidget(parent),
      action_pointer_(new UserAction_t),
      game_pointer_(new GameInfo_t),
      controller_(new s21::Controller(new s21::Model())),
      timer_(new QTimer(this)) {
  game_pointer_ = controller_->GetGame();
  *action_pointer_ = Start;
  connect(timer_, &QTimer::timeout, this, &SnakeWidget::GameLoop);
  timer_->start(300);
  setFocusPolicy(Qt::StrongFocus);
}

/**
 * @brief Constructs an InfoSnake widget with a given parent.
 *
 * This constructor initializes the InfoSnake widget, setting up the layout
 * and labels for displaying the high score, current score, and level. It
 * creates a vertical box layout and adds QLabel widgets to display
 * "High Score", "Score", and "Level" with initial values of 0.
 *
 * @param parent The parent widget of the InfoSnake.
 */

s21::InfoSnake::InfoSnake(QWidget *parent) : QWidget(parent) {
  QVBoxLayout *layout = new QVBoxLayout(this);
  high_score_label_ = new QLabel("High Score: 0", this);
  score_label_ = new QLabel("Score: 0", this);
  level_label_ = new QLabel("Level: 0", this);
  layout->addWidget(high_score_label_);
  layout->addWidget(score_label_);
  layout->addWidget(level_label_);
  setLayout(layout);
}

/**
 * @brief Handles the paint event to render the snake game_pointer_.
 *
 * This function uses QPainter to draw the snake and the apple on the widget.
 * It iterates over the snake parts and fills pixels where the snake is
 * occupied, and also draws the apple's position. The function supports
 * different colors for the snake and apple.
 */
void s21::SnakeWidget::paintEvent(QPaintEvent *) {
  QPainter painter(this);
  std::vector<s21::Head> snake = controller_->GetSnake();
  painter.setBrush(Qt::green);
  for (const auto &part : snake) {
    painter.fillRect(part.x * pixel, part.y * pixel, pixel, pixel,
                     Qt::darkGreen);
  }
  s21::Head apple = controller_->GetApple();
  painter.setBrush(Qt::red);
  painter.fillRect(apple.x * pixel, apple.y * pixel, pixel, pixel,
                   Qt::darkYellow);
}

/**
 * @brief Handles key press events to control the game_pointer_.
 *
 * This function interprets key presses to perform game_pointer_ actions.
 * When a relevant key is pressed, the corresponding action is
 * updated in the UserAction_t structure, and the game_pointer_ state
 * changes accordingly. The function supports movement keys,
 * a key for pausing the game_pointer_, and a key for terminating the
 * game_pointer_.
 */
void s21::SnakeWidget::keyPressEvent(QKeyEvent *event) {
  switch (event->key()) {
    case Qt::Key_Up:
      *action_pointer_ = Up;
      break;
    case Qt::Key_Down:
      *action_pointer_ = Down;
      break;
    case Qt::Key_Left:
      *action_pointer_ = Left;
      break;
    case Qt::Key_Right:
      *action_pointer_ = Right;
      break;
    case Qt::Key_Space:
      *action_pointer_ = Action;
      break;
    case Qt::Key_F8:
      *action_pointer_ = Pause;
      break;
    case Qt::Key_Escape:
      *action_pointer_ = Terminate;
      break;
    default:
      break;
  }
  controller_->ChangeState(action_pointer_);
  repaint();
}

/**
 * @brief Timer callback to update the game_pointer_ state.
 *
 * Reads current high score from file_, moves the block_pointer_ down if
 * the game_pointer_ is not paused, checks if the game_pointer_ is over and if
 * so sets the game_pointer_ state to not running and writes the high score to
 * file_. Otherwise updates the interface with current game_pointer_ state.
 */
void s21::SnakeWidget::GameLoop() {
  if (controller_->IsRunning()) {
    file_->ReadHightScore(game_pointer_, snake_filename_);
    controller_->ChangeState(action_pointer_);
    emit UpdateInfo(game_pointer_);
    repaint();
    file_->WriteHightScore(game_pointer_, snake_filename_);
  } else {
    emit GameOverWidget();
  }
}

/**
 * @brief Construct a new MainWindow object
 *
 * This constructor of the class is responsible for initializing new window of
 * the application. It sets up the UI, adds all needed pages to the stacked
 * widget and connects all buttons to their respective slots.
 *
 * @param parent The parent widget of the new window.
 */
s21::MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui_(new Ui::MainWindow) {
  ui_->setupUi(this);
  ui_->stackedWidget->addWidget(ui_->page_4);
  ui_->stackedWidget->addWidget(ui_->page_3);
  ui_->stackedWidget->addWidget(ui_->page_2);
  ui_->stackedWidget->addWidget(ui_->page);

  connect(ui_->pushButton, &QPushButton::clicked, this,
          &MainWindow::TetrisClicked);
  connect(ui_->pushButton_2, &QPushButton::clicked, this,
          &MainWindow::SnakeClicked);
  connect(ui_->pushButton_3, &QPushButton::clicked, this, &MainWindow::close);
  connect(ui_->pushButton_4, &QPushButton::clicked, this,
          &MainWindow::GameOverWidget);
}

/**
 * @brief Slot to handle the Snake game_pointer_ button click event.
 *
 * This method sets the current page of the stacked widget to the Snake
 * game_pointer_ view, initializes the Snake game_pointer_ widget and the
 * corresponding information widget, and sets up the layouts for these widgets.
 * Additionally, it connects the Snake game_pointer_ widget's signals to update
 * the game_pointer_ info and handle game_pointer_ over events, switching back
 * to the previous page when the game_pointer_ is over.
 */

void s21::MainWindow::SnakeClicked() {
  ui_->stackedWidget->setCurrentIndex(3);
  snake_widget_ = new SnakeWidget(ui_->widget_10);
  info_snake_ = new InfoSnake(ui_->widget_11);
  QVBoxLayout *layoutSnake = new QVBoxLayout(ui_->widget_10);
  layoutSnake->addWidget(snake_widget_);
  QVBoxLayout *info_layout = new QVBoxLayout(ui_->widget_11);
  info_layout->addWidget(info_snake_);
  connect(snake_widget_, &SnakeWidget::UpdateInfo, info_snake_,
          &InfoSnake::UpdateInfo);
  connect(snake_widget_, &SnakeWidget::GameOverWidget,
          [this]() { ui_->stackedWidget->setCurrentIndex(2); });
}

/**
 * @brief Slot to handle the Tetris game_pointer_ button click event.
 *
 * This method sets the current page of the stacked widget to the Tetris
 * game_pointer_ view, initializes the Tetris game_pointer_ widget and the
 * corresponding info and next figure widgets, and sets up the layouts for these
 * widgets. Additionally, it connects the Tetris game_pointer_ widget's signals
 * to update the game_pointer_ info and handle game_pointer_ over events,
 * switching back to the previous page when the game_pointer_ is over.
 */

void s21::MainWindow::TetrisClicked() {
  ui_->stackedWidget->setCurrentIndex(1);
  tetris_widget_ = new TetrisWidget(ui_->widget);
  info_tetris_ = new InfoTetris(tetris_widget_, ui_->widget_2);
  next_figure_tetris_ = new NextFigureTetris(tetris_widget_, ui_->widget_3);
  QVBoxLayout *layout = new QVBoxLayout(ui_->widget);
  layout->addWidget(tetris_widget_);
  QVBoxLayout *info_layout = new QVBoxLayout(ui_->widget_2);
  info_layout->addWidget(info_tetris_);
  QVBoxLayout *next_fugure_layout = new QVBoxLayout(ui_->widget_3);
  next_fugure_layout->addWidget(next_figure_tetris_);
  connect(tetris_widget_, &TetrisWidget::updateInfo, info_tetris_,
          &InfoTetris::updateInfo);
  connect(tetris_widget_, &TetrisWidget::GameOverWidget,
          [this]() { ui_->stackedWidget->setCurrentIndex(2); });
}