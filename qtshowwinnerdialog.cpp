#include "qtshowwinnerdialog.h"

#include "ui_qtshowwinnerdialog.h"

ribi::con3::QtShowWinnerDialog::QtShowWinnerDialog(const Winner winner, QWidget *parent) noexcept
  : QDialog(parent),
    ui(std::make_unique<Ui::QtShowWinnerDialog>())
{
  ui->setupUi(this);
  const bool is_draw{winner == Winner::draw};
  const QString text{is_draw ? "Draw" : "Winner"};
  setWindowTitle(text);
  ui->label_title->setText(text);
  ui->label_footer->setText(text);
  ui->label_image->setPixmap(QPixmap(
    is_draw
      ? QString(":/images/ConnectThreeEmpty.png")
      : QString(":/images/ConnectThreePlayer%1.png").arg(static_cast<int>(winner))
  ));
}

//Defined here, as only here the complete type of the user interface is known
ribi::con3::QtShowWinnerDialog::~QtShowWinnerDialog() noexcept = default;

void ribi::con3::QtShowWinnerDialog::mousePressEvent(QMouseEvent *)
{
  close();
}
