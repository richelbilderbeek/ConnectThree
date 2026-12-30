#ifndef QTSELECTPLAYERWIDGET_H
#define QTSELECTPLAYERWIDGET_H

#include <bitset>

#include <QWidget>

namespace ribi {
namespace con3 {

///Lets the user select, for each player, if it is a human or a computer
class QtSelectPlayerWidget : public QWidget
{
  Q_OBJECT

public:
  explicit QtSelectPlayerWidget(QWidget *parent = nullptr);
  const std::bitset<3>& GetIsPlayerHuman() const { return m_is_player_human; }

protected:
  void mousePressEvent(QMouseEvent * e) override final;
  void paintEvent(QPaintEvent *) override final;

private:
  std::bitset<3> m_is_player_human;
};

} //~namespace con3
} //~namespace ribi

#endif // QTSELECTPLAYERWIDGET_H
