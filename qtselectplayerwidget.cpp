#include "qtselectplayerwidget.h"

#include <QImage>
#include <QMouseEvent>
#include <QPainter>

namespace {

///The width and height of a symbol, in pixels
const int sprite_size{50};

} //~namespace

ribi::con3::QtSelectPlayerWidget::QtSelectPlayerWidget(QWidget *parent)
  : QWidget(parent),
    m_is_player_human("111")
{
  setFixedSize(2 * sprite_size, 3 * sprite_size);
}

void ribi::con3::QtSelectPlayerWidget::mousePressEvent(QMouseEvent * e)
{
  const int column{static_cast<int>(e->position().x()) / sprite_size};
  const int row{static_cast<int>(e->position().y()) / sprite_size};
  m_is_player_human[row] = column == 0;
  update();
}

void ribi::con3::QtSelectPlayerWidget::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  for (int i = 0; i != 3; ++i)
  {
    const bool is_human{m_is_player_human[i]};
    const QString human{QString(":/images/ConnectThreePlayer%1%2.png").arg(i + 1).arg(is_human ? "" : "Grey")};
    const QString computer{QString(":/images/ConnectThreeComputer%1.png").arg(is_human ? QString("Grey") : QString::number(i + 1))};
    painter.drawImage(0, i * sprite_size, QImage(human));
    painter.drawImage(sprite_size, i * sprite_size, QImage(computer));
  }
}
