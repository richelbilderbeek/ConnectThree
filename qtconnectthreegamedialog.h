#ifndef QTCONNECTTHREEGAMEDIALOG_H
#define QTCONNECTTHREEGAMEDIALOG_H

#include <bitset>
#include <memory>

#include <QDialog>

namespace Ui {
  class QtConnectThreeGameDialog;
}

namespace ribi {
namespace con3 {

class QtConnectThreeWidget;

///Shows the board and whose turn it is
class QtGameDialog : public QDialog
{
  Q_OBJECT

public:
  explicit QtGameDialog(
    const std::bitset<3>& is_player_human,
    QWidget *parent = nullptr
  ) noexcept;
  QtGameDialog(const QtGameDialog&) = delete;
  QtGameDialog& operator=(const QtGameDialog&) = delete;
  ~QtGameDialog() noexcept;

private:
  std::unique_ptr<Ui::QtConnectThreeGameDialog> ui;
  QtConnectThreeWidget * const m_board; //Management handled by QDialog

  ///Shows whose turn it is.
  ///Shows the winner if the game has ended, else lets a computer do its move
  void OnValidMove() noexcept;
};

} //~namespace con3
} //~namespace ribi

#endif // QTCONNECTTHREEGAMEDIALOG_H
