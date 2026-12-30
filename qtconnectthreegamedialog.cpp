#include "qtconnectthreegamedialog.h"

#include <QTimer>

#include "qtconnectthreewidget.h"
#include "qtshowwinnerdialog.h"
#include "ui_qtconnectthreegamedialog.h"

ribi::con3::QtGameDialog::QtGameDialog(
  const std::bitset<3>& is_player_human,
  QWidget *parent
) noexcept
  : QDialog(parent),
    ui(std::make_unique<Ui::QtConnectThreeGameDialog>()),
    m_board{std::make_unique<QtConnectThreeWidget>(is_player_human, this).release()}
{
  ui->setupUi(this);
  ui->layout_board->addWidget(m_board);
  QObject::connect(ui->button_quit, &QPushButton::clicked, this, &QDialog::close);
  QObject::connect(m_board, &QtConnectThreeWidget::valid_move, this, &QtGameDialog::OnValidMove);
#ifdef Q_OS_WASM
  // The web page is the window
  setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
  setWindowState(Qt::WindowFullScreen);
#endif
  OnValidMove();
}

//Defined here, as only here the complete type of the user interface is known
ribi::con3::QtGameDialog::~QtGameDialog() noexcept = default;

void ribi::con3::QtGameDialog::OnValidMove() noexcept
{
  const Game& game{m_board->GetGame()};
  const int active{PlayerToIndex(game.GetActivePlayer())};
  QLabel * const labels[] = { ui->label_player1, ui->label_player2, ui->label_player3 };
  for (int i = 0; i != 3; ++i)
  {
    labels[i]->setPixmap(QPixmap(
      QString(":/images/ConnectThreePlayer%1%2.png").arg(i + 1).arg(i == active ? "" : "Grey")
    ));
  }

  if (game.GetWinner() == Winner::no_winner)
  {
    if (m_board->IsComputerTurn())
    {
      QTimer::singleShot(100, m_board, &QtConnectThreeWidget::DoComputerTurn);
    }
    return;
  }
  QtShowWinnerDialog * const d{std::make_unique<QtShowWinnerDialog>(game.GetWinner(), this).release()};
  QObject::connect(d, &QDialog::finished, this, &QWidget::close);
  d->open();
}
