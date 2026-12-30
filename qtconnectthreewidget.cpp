#include "qtconnectthreewidget.h"

#include <cassert>

#include <QMouseEvent>
#include <QPainter>

namespace {

///The width and height of a square, in pixels
const int square_size{50};

///The images of an empty square and of each player
std::vector<QImage> read_images()
{
  std::vector<QImage> images;
  for (const QString name: { "Empty", "Player1", "Player2", "Player3" })
  {
    images.push_back(QImage(":/images/ConnectThree" + name + ".png"));
  }
  return images;
}

} //~namespace

ribi::con3::QtConnectThreeWidget::QtConnectThreeWidget(
  const std::bitset<3>& is_player_human,
  QWidget *parent
) : QWidget(parent),
    m_game{},
    m_is_player_human{is_player_human},
    m_images{read_images()}
{
  setFixedSize(m_game.GetCols() * square_size, m_game.GetRows() * square_size);
}

void ribi::con3::QtConnectThreeWidget::DoComputerTurn()
{
  assert(IsComputerTurn());
  DoMove(m_game.SuggestMove(m_is_player_human));
}

void ribi::con3::QtConnectThreeWidget::DoMove(const Move& move)
{
  m_game.DoMove(move);
  update();
  emit valid_move();
}

bool ribi::con3::QtConnectThreeWidget::IsComputerTurn() const noexcept
{
  return !m_is_player_human[PlayerToIndex(m_game.GetActivePlayer())];
}

void ribi::con3::QtConnectThreeWidget::mousePressEvent(QMouseEvent * e)
{
  //Disable clicking if it's the computer's turn or if the game has ended
  if (IsComputerTurn() || m_game.GetWinner() != Winner::no_winner) return;

  const Move move{
    static_cast<int>(e->position().x()) / square_size,
    static_cast<int>(e->position().y()) / square_size
  };
  if (m_game.CanDoMove(move.x, move.y)) DoMove(move);
}

void ribi::con3::QtConnectThreeWidget::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  for (int y = 0; y != m_game.GetRows(); ++y)
  {
    for (int x = 0; x != m_game.GetCols(); ++x)
    {
      painter.drawImage(
        x * square_size,
        y * square_size,
        m_images[static_cast<int>(m_game.GetSquare(x, y))]
      );
    }
  }
}
