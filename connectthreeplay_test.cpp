// Tests that play many games, so all moves of the computer are tried
#include <cstdlib>
#include <iostream>
#include <sstream>

#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include <boost/test/unit_test.hpp>

#include "connectthreegame.h"
#include "connectthreemenudialog.h"
#include "connectthreeresources.h"
#include "connectthreewidget.h"

using namespace ribi;
using namespace ribi::con3;

namespace {

///Collects std::cout
struct CoutCatcher
{
  CoutCatcher() : m_out{}, m_old{std::cout.rdbuf(m_out.rdbuf())} {}
  CoutCatcher(const CoutCatcher&) = delete;
  CoutCatcher& operator=(const CoutCatcher&) = delete;
  ~CoutCatcher() { std::cout.rdbuf(m_old); }
  std::string Get() const { return m_out.str(); }
  private:
  std::ostringstream m_out;
  std::streambuf * const m_old;
};

} //~namespace

BOOST_AUTO_TEST_CASE(computers_play_many_games)
{
  std::srand(42);
  for (int i = 0; i != 1000; ++i)
  {
    const int n_cols{3 + (i % 13)};
    const int n_rows{3 + ((i / 13) % 7)};
    Game g(n_cols, n_rows);
    const std::bitset<3> is_player_human(i % 8);
    while (g.GetWinner() == Winner::no_winner)
    {
      g.DoMove(g.SuggestMove(is_player_human));
    }
    std::stringstream s;
    s << g;
    BOOST_CHECK_EQUAL(s.str().size(), static_cast<std::size_t>((n_cols + 1) * n_rows));
  }
}

BOOST_AUTO_TEST_CASE(game_can_restart)
{
  Game g(5, 5);
  g.DoMove(0, 0);
  g.Restart();
  BOOST_CHECK(g.GetSquare(0, 0) == Square::empty);
  BOOST_CHECK(g.GetActivePlayer() == Player::player1);
}

BOOST_AUTO_TEST_CASE(widget_lets_computers_play)
{
  ConnectThreeWidget w(std::bitset<3>(0), 5, 5);
  BOOST_CHECK(w.IsComputerTurn());
  while (w.GetGame().GetWinner() == Winner::no_winner)
  {
    w.Tick();
  }
  w.SetIsPlayerHuman(std::bitset<3>(0)); //Nothing changes
  BOOST_CHECK(w.GetGame().GetWinner() != Winner::no_winner);
  w.SetIsPlayerHuman(std::bitset<3>(7)); //Restarts the game
  BOOST_CHECK(w.GetGame().GetWinner() == Winner::no_winner);
  BOOST_CHECK(!w.IsComputerTurn());
  w.Tick(); //Waits for the human
  BOOST_CHECK(w.GetGame().GetSquare(0, 0) == Square::empty);
  BOOST_CHECK(!ConnectThreeWidget::GetVersion().empty());
  BOOST_CHECK_EQUAL(ConnectThreeWidget::CreateDefaultIsPlayerHuman(), std::bitset<3>(7));
}

BOOST_AUTO_TEST_CASE(widget_lets_humans_select_and_move)
{
  ConnectThreeWidget w(std::bitset<3>(7), 5, 5);
  BOOST_CHECK(w.CanSelect(4, 4));
  BOOST_CHECK(!w.CanSelect(5, 4));
  w.Select(2, 2);
  BOOST_CHECK(w.CanDoMove());
  w.DoMove();
  BOOST_CHECK(w.GetGame().GetSquare(2, 2) == Square::player1);
  w.Select(1, 1);
  w.DoMove();
  BOOST_CHECK(w.GetGame().GetSquare(1, 1) == Square::player2);
  w.DoComputerMove();
  w.SuggestMove();
  BOOST_CHECK(w.IsHuman(Player::player3));
}

BOOST_AUTO_TEST_CASE(menu_dialog_plays_a_game)
{
  con3::MenuDialog d;
  {
    CoutCatcher c;
    BOOST_CHECK_EQUAL(d.Execute({"connectthree"}), 0);
    BOOST_CHECK(c.Get().find("game") != std::string::npos);
  }
  {
    CoutCatcher c;
    BOOST_CHECK_EQUAL(d.Execute({"connectthree", "--nonsense"}), 1);
    BOOST_CHECK_EQUAL(d.Execute({"connectthree", "--about"}), 0);
    BOOST_CHECK_EQUAL(d.Execute({"connectthree", "--history"}), 0);
  }
}

BOOST_AUTO_TEST_CASE(menu_dialog_shows_the_winner)
{
  BOOST_CHECK_EQUAL(con3::MenuDialog::GetWinnerText(Winner::player1), "Player 1 won the game");
  BOOST_CHECK_EQUAL(con3::MenuDialog::GetWinnerText(Winner::player2), "Player 2 won the game");
  BOOST_CHECK_EQUAL(con3::MenuDialog::GetWinnerText(Winner::player3), "Player 3 won the game");
  BOOST_CHECK_EQUAL(con3::MenuDialog::GetWinnerText(Winner::draw), "The game ended in a draw");
}

BOOST_AUTO_TEST_CASE(resources_are_created_and_removed)
{
  //Work in an empty folder, as the files are removed afterwards
  const QTemporaryDir folder;
  const QString original_folder{QDir::currentPath()};
  QDir::setCurrent(folder.path());
  const Resources r;
  BOOST_CHECK(QFile::exists(r.GetIconFilename().c_str()));
  //Creating them again does nothing
  const Resources again;
  BOOST_CHECK(!r.GetCss().empty());
  BOOST_CHECK_EQUAL(r.GetQuitText(), "Quit");
  BOOST_CHECK_EQUAL(r.GetWinnerText(), "Winner");
  r.RemoveFiles();
  BOOST_CHECK(!QFile::exists(r.GetIconFilename().c_str()));
  QDir::setCurrent(original_folder);
}
