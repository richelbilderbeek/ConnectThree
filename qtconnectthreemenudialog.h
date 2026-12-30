#ifndef QTCONNECTTHREEMENUDIALOG_H
#define QTCONNECTTHREEMENUDIALOG_H

#include <memory>

#include <QDialog>

namespace Ui {
  class QtConnectThreeMenuDialog;
}

namespace ribi {
namespace con3 {

class QtSelectPlayerWidget;

///The menu, at which the players are selected
class QtMenuDialog : public QDialog
{
  Q_OBJECT

public:
  explicit QtMenuDialog(QWidget *parent = nullptr);
  QtMenuDialog(const QtMenuDialog&) = delete;
  QtMenuDialog& operator=(const QtMenuDialog&) = delete;
  ~QtMenuDialog() noexcept;

private:
  std::unique_ptr<Ui::QtConnectThreeMenuDialog> ui;
  QtSelectPlayerWidget * const m_select; //Management handled by QDialog

private slots:

  void on_button_start_clicked() noexcept;
  void on_button_about_clicked() noexcept;
};

} //~namespace con3
} //~namespace ribi

#endif // QTCONNECTTHREEMENUDIALOG_H
