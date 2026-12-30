#include "qtconnectthreemenudialog.h"

#include <QMessageBox>

#include "connectthreemenudialog.h"
#include "qtconnectthreegamedialog.h"
#include "qtselectplayerwidget.h"
#include "ui_qtconnectthreemenudialog.h"

ribi::con3::QtMenuDialog::QtMenuDialog(QWidget *parent)
  : QDialog(parent),
    ui(std::make_unique<Ui::QtConnectThreeMenuDialog>()),
    m_select{std::make_unique<QtSelectPlayerWidget>(this).release()}
{
  ui->setupUi(this);
  ui->layout_players->addWidget(m_select);
  QObject::connect(ui->button_quit, &QPushButton::clicked, this, &QDialog::close);
#ifdef Q_OS_WASM
  // The web page is the window, which cannot be quit
  setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
  setWindowState(Qt::WindowFullScreen);
  ui->button_quit->hide();
#endif
}

//Defined here, as only here the complete type of the user interface is known
ribi::con3::QtMenuDialog::~QtMenuDialog() noexcept = default;

void ribi::con3::QtMenuDialog::on_button_start_clicked() noexcept
{
  QtGameDialog * const game{std::make_unique<QtGameDialog>(m_select->GetIsPlayerHuman(), this).release()};
  game->setAttribute(Qt::WA_DeleteOnClose);
  QObject::connect(game, &QDialog::finished, this, &QWidget::show);
  hide();
  game->show();
}

void ribi::con3::QtMenuDialog::on_button_about_clicked() noexcept
{
  const About about{MenuDialog().GetAbout()};
  QStringList lines;
  for (const std::string& line: about.CreateAboutText()) lines << QString::fromStdString(line);
  QStringList history;
  for (const std::string& line: about.CreateVersionHistory()) history << QString::fromStdString(line);
  QMessageBox * const box{std::make_unique<QMessageBox>(this).release()};
  box->setAttribute(Qt::WA_DeleteOnClose);
  box->setStyleSheet("QPushButton { font: 16px }");
  box->setWindowTitle("About");
  box->setIconPixmap(QPixmap(":/images/ConnectThreePlayer1.png"));
  box->setText(lines.join('\n'));
  box->setInformativeText(history.join('\n'));
  box->open();
}
