#ifndef QTCONNECTTHREEWIDGET_H
#define QTCONNECTTHREEWIDGET_H

#include <bitset>
#include <vector>

#include <QImage>
#include <QWidget>

#include "connectthreegame.h"

namespace ribi {
namespace con3 {

///Shows the board and lets humans and computers do their moves.
///Keeps track of which players are human
class QtConnectThreeWidget : public QWidget
{
  Q_OBJECT

public:
  explicit QtConnectThreeWidget(
    const std::bitset<3>& is_player_human,
    QWidget *parent = nullptr
  );

  ///Let the computer do a move
  void DoComputerTurn();
  const Game& GetGame() const noexcept { return m_game; }
  bool IsComputerTurn() const noexcept;

signals:
  ///Emitted after each valid move, which may have ended the game
  void valid_move();

protected:
  void mousePressEvent(QMouseEvent * e) override final;
  void paintEvent(QPaintEvent *) override final;

private:
  Game m_game;
  const std::bitset<3> m_is_player_human;

  ///The images of an empty square and of each player
  const std::vector<QImage> m_images;

  void DoMove(const Move& move);
};

} //~namespace con3
} //~namespace ribi

#endif // QTCONNECTTHREEWIDGET_H
