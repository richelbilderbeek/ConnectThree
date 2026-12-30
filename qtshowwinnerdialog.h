#ifndef QTSHOWWINNERDIALOG_H
#define QTSHOWWINNERDIALOG_H

#include <memory>

#include <QDialog>

#include "connectthreewinner.h"

namespace Ui {
  class QtShowWinnerDialog;
}

namespace ribi {
namespace con3 {

///Shows who won the game. Closes when clicked
class QtShowWinnerDialog : public QDialog
{
  Q_OBJECT

public:
  explicit QtShowWinnerDialog(const Winner winner, QWidget *parent = nullptr) noexcept;
  QtShowWinnerDialog(const QtShowWinnerDialog&) = delete;
  QtShowWinnerDialog& operator=(const QtShowWinnerDialog&) = delete;
  ~QtShowWinnerDialog() noexcept;

protected:
  void mousePressEvent(QMouseEvent *) override final;

private:
  std::unique_ptr<Ui::QtShowWinnerDialog> ui;
};

} //~namespace con3
} //~namespace ribi

#endif // QTSHOWWINNERDIALOG_H
