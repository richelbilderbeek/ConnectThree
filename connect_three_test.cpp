// The test of each requirement of Connect Three, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

#include <QDir>
#include <QFile>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>

#include "about.h"
#include "connectthreegame.h"
#include "connectthreemenudialog.h"
#include "help.h"
#include "menudialog.h"
#include "qtconnectthreegamedialog.h"
#include "qtconnectthreemenudialog.h"
#include "qtconnectthreewidget.h"
#include "qtselectplayerwidget.h"
#include "qtshowwinnerdialog.h"

using namespace ribi::con3;

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("connect_three_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "connect_three_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

const std::bitset<3> all_humans("111");
const std::bitset<3> all_computers("000");

/// Do these moves, in which the players take turns
void do_moves(Game& game, const std::vector<Move>& moves)
{
  for (const Move& move: moves) game.DoMove(move);
}

/// Click on a square of the board
void click(QtConnectThreeWidget& board, const int x, const int y)
{
  QTest::mouseClick(&board, Qt::LeftButton, {}, QPoint((x * 50) + 25, (y * 50) + 25));
}

/// Select if the player is a human, in the menu
void select(const QtMenuDialog& menu, const int player, const bool is_human)
{
  QTest::mouseClick(menu.findChild<QtSelectPlayerWidget*>(), Qt::LeftButton, {}, QPoint(is_human ? 25 : 75, (player * 50) + 25));
}

void click_button(const QWidget& widget, const QString& text)
{
  for (QPushButton * const button: widget.findChildren<QPushButton*>())
  {
    if (button->text() == text)
    {
      button->click();
      return;
    }
  }
  throw std::runtime_error("No button " + text.toStdString());
}

/// What a label looks like
QImage get_image(const QWidget& widget, const QString& label)
{
  return widget.findChild<QLabel*>(label)->pixmap().toImage().convertToFormat(QImage::Format_RGB32);
}

QImage get_sprite(const QString& name)
{
  const QImage image{":/images/ConnectThree" + name + ".png"};
  if (image.isNull()) throw std::runtime_error("No image " + name.toStdString());
  return image.convertToFormat(QImage::Format_RGB32);
}

/// What a square of the board looks like
QImage get_square(QtConnectThreeWidget& board, const int x, const int y)
{
  return board.grab(QRect(x * 50, y * 50, 50, 50)).toImage().convertToFormat(QImage::Format_RGB32);
}

/// Moves after which red has won
const std::vector<Move> red_wins{{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 1}, {1, 2}, {2, 0}};

/// Collects std::cout
class cout_catcher
{
public:
  cout_catcher() : m_old{std::cout.rdbuf(m_out.rdbuf())} {}
  cout_catcher(const cout_catcher&) = delete;
  cout_catcher& operator=(const cout_catcher&) = delete;
  ~cout_catcher() { std::cout.rdbuf(m_old); }
  QString get() const { return QString::fromStdString(m_out.str()); }
private:
  std::ostringstream m_out;
  std::streambuf * const m_old;
};

/// A minimal menu, to test the default command-line options
class test_menu final : public ribi::MenuDialog
{
public:
  ribi::About GetAbout() const noexcept override
  {
    return ribi::About("Author", "Title", "Description", "Today", "2026", "https://example.com", GetVersion(), GetVersionHistory());
  }
  ribi::Help GetHelp() const noexcept override
  {
    return ribi::Help("Title", "Description", { ribi::Help::Option('x', "extra", "an extra option") }, { "Title -x" });
  }
  std::string GetVersion() const noexcept override { return "1.0"; }
  std::vector<std::string> GetVersionHistory() const noexcept override { return { "2026-01-01: version 1.0" }; }
  int m_n_specific{0};
private:
  int ExecuteSpecific(const std::vector<std::string>&) noexcept override { ++m_n_specific; return 42; }
};

} // namespace

class connect_three_test : public QObject
{
  Q_OBJECT

private slots:

  void about_creates_texts()
  {
    ribi::About a{test_menu().GetAbout()};
    a.AddLibrary("Test library version: 1.0");
    QVERIFY(!a.CreateAboutText().empty());
    QCOMPARE(a.CreateLibrariesUsedText().size(), std::size_t(3));
    QVERIFY(!a.CreateLicenceText().empty());
    QCOMPARE(a.CreateVersionHistory().size(), std::size_t(3));
    QCOMPARE(a.GetAuthor(), "Author");
    QCOMPARE(a.GetDefaultAuthor(), "Richel Bilderbeek");
    QCOMPARE(a.GetFileDescription(), "Description");
    QCOMPARE(a.GetFileTitle(), "Title");
    QCOMPARE(a.GetProgrammedAt(), "Today");
    QCOMPARE(a.GetUrl(), "https://example.com");
    QCOMPARE(a.GetYears(), "2026");
    QCOMPARE(a.GetVersion(), "1.0");
    QCOMPARE(a.GetVersionHistory().size(), std::size_t(1));
  }

  void help_rejects_bad_options()
  {
    using ribi::Help;
    // Too long to fit on a line
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Help::Option('x', "extra", std::string(100, 'x')));
    // Same short option as a default one
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Help("T", "D", { Help::Option('a', "extra", "x") }, {}));
    // Same long option as a default one
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Help("T", "D", { Help::Option('x', "about  ", "x") }, {}));
    std::ostringstream s;
    s << test_menu().GetHelp();
    QVERIFY(s.str().find("--extra") != std::string::npos);
  }

  void menu_handles_default_options()
  {
    test_menu d;
    const char * const argv[] = { "test", "--about" };
    QCOMPARE(ribi::MenuDialog::ConvertArguments(2, argv).size(), std::size_t(2));
    for (const std::string arg: { "--about", "--help", "--history", "--licence", "--license", "--version", "-a", "-h", "-i", "-l", "-v" })
    {
      const cout_catcher c;
      QCOMPARE(d.Execute({ "test", arg }), 0);
      QVERIFY(!c.get().isEmpty());
    }
    QCOMPARE(d.m_n_specific, 0);
    QCOMPARE(d.Execute({ "test" }), 42);
    QCOMPARE(d.Execute({ "test", "--nonsense" }), 42);
    QCOMPARE(d.m_n_specific, 2);
  }

  void console_rejects_unknown_options()
  {
    const cout_catcher c;
    QCOMPARE(ribi::con3::MenuDialog().Execute({ "connect_three_console", "--nonsense" }), 1);
    QVERIFY(c.get().contains("help menu"));
  }

  void console_shows_who_won()
  {
    QCOMPARE(ribi::con3::MenuDialog::GetWinnerText(Winner::player1), "Player 1 won the game");
    QCOMPARE(ribi::con3::MenuDialog::GetWinnerText(Winner::player2), "Player 2 won the game");
    QCOMPARE(ribi::con3::MenuDialog::GetWinnerText(Winner::player3), "Player 3 won the game");
    QCOMPARE(ribi::con3::MenuDialog::GetWinnerText(Winner::draw), "The game ended in a draw");
  }

  void computers_play_many_games()
  {
    std::srand(42);
    for (int i = 0; i != 1000; ++i)
    {
      const int n_cols{1 + (i % 13)};
      const int n_rows{1 + ((i / 13) % 7)};
      Game game(n_cols, n_rows);
      while (game.GetWinner() == Winner::no_winner) game.DoMove(game.SuggestMove(std::bitset<3>(i % 8)));
      std::ostringstream s;
      s << game;
      QCOMPARE(s.str().size(), static_cast<std::size_t>((n_cols + 1) * n_rows));
    }
  }

  void computer_starts_next_to_the_others()
  {
    std::srand(42);
    Game game;
    game.DoMove({5, 5}); // Red
    // Blue is next to the human that is not the next player
    const Move blue{game.SuggestMove(std::bitset<3>("001"))};
    QCOMPARE(std::abs(blue.x - 5) + std::abs(blue.y - 5), 1);
  }

  void computer_likes_diagonals()
  {
    std::srand(42);
    Game game;
    do_moves(game, {{5, 5}, {12, 0}, {15, 7}, {6, 6}, {0, 7}, {10, 2}});
    const Move red{game.SuggestMove(all_humans)};
    QVERIFY((red.x == 5 && red.y == 6) || (red.x == 6 && red.y == 5));
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/ConnectThree/(blob/main/connect_three_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Connect Three is a turn-based tic-tac-toe-like game for one, two or three players
  void game_is_tic_tac_toe_like()
  {
    QVERIFY(read("docs/README.md").contains("Connect Three is a turn-based tic-tac-toe-like game\nfor one, two or three players"));
  }

  /// Tests R2.2: The goal is to get three in a row, horizontally or vertically. Diagonally does not count
  void goal_is_three_in_a_row()
  {
    Game horizontal;
    do_moves(horizontal, {{3, 3}, {0, 0}, {0, 2}, {4, 3}, {0, 6}, {8, 0}, {5, 3}});
    QCOMPARE(horizontal.GetWinner(), Winner::player1);
    Game vertical;
    do_moves(vertical, {{3, 3}, {0, 0}, {0, 2}, {3, 5}, {0, 6}, {8, 0}, {3, 4}});
    QCOMPARE(vertical.GetWinner(), Winner::player1);
    Game diagonal;
    do_moves(diagonal, {{3, 3}, {0, 0}, {0, 2}, {4, 4}, {0, 6}, {8, 0}, {5, 5}});
    QCOMPARE(diagonal.GetWinner(), Winner::no_winner);
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_by_clicking()
  {
    QtConnectThreeWidget board(all_humans);
    for (const Qt::Key key: { Qt::Key_Space, Qt::Key_Return }) QTest::keyClick(&board, key);
    QCOMPARE(board.GetGame().GetActivePlayer(), Player::player1);
    click(board, 15, 7);
    QCOMPARE(board.GetGame().GetSquare(15, 7), Square::player1);
  }

  /// Tests R3.1: The game starts with an empty board of 16 x 8 squares
  void game_starts_with_an_empty_board()
  {
    const QtGameDialog d(all_humans);
    const Game& game{d.findChild<QtConnectThreeWidget*>()->GetGame()};
    QCOMPARE(game.GetCols(), 16);
    QCOMPARE(game.GetRows(), 8);
    for (int y = 0; y != 8; ++y)
    {
      for (int x = 0; x != 16; ++x) QCOMPARE(game.GetSquare(x, y), Square::empty);
    }
  }

  /// Tests R3.2: The players take turns: first red, then blue, then green
  void players_take_turns()
  {
    QtConnectThreeWidget board(all_humans);
    const std::array<Player, 3> players{Player::player1, Player::player2, Player::player3};
    const std::array<Square, 3> squares{Square::player1, Square::player2, Square::player3};
    for (int i = 0; i != 9; ++i)
    {
      QCOMPARE(board.GetGame().GetActivePlayer(), players[i % 3]);
      const int x{i};
      const int y{i % 2};
      click(board, x, y);
      QCOMPARE(board.GetGame().GetSquare(x, y), squares[i % 3]);
    }
  }

  /// Tests R3.3: A square that has a symbol cannot be used again
  void square_can_be_used_once()
  {
    QtConnectThreeWidget board(all_humans);
    QSignalSpy spy(&board, &QtConnectThreeWidget::valid_move);
    click(board, 1, 2);
    click(board, 1, 2);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(board.GetGame().GetSquare(1, 2), Square::player1);
    QCOMPARE(board.GetGame().GetActivePlayer(), Player::player2);
    // There is nothing outside of the board
    for (const QPoint p: { QPoint(-1, 0), QPoint(0, -1), QPoint(16, 0), QPoint(0, 8) })
    {
      QVERIFY(!board.GetGame().CanDoMove(p.x(), p.y()));
    }
  }

  /// Tests R3.4: A player that gets three in a row wins, which ends the game
  void three_in_a_row_ends_the_game()
  {
    QtConnectThreeWidget board(all_humans);
    for (const Move& move: red_wins)
    {
      QCOMPARE(board.GetGame().GetWinner(), Winner::no_winner);
      click(board, move.x, move.y);
    }
    QCOMPARE(board.GetGame().GetWinner(), Winner::player1);
    // Nobody can do a move anymore
    click(board, 10, 5);
    QCOMPARE(board.GetGame().GetSquare(10, 5), Square::empty);
  }

  /// Tests R3.5: The game ends in a draw when the board is full and nobody has three in a row
  void full_board_is_a_draw()
  {
    Game game(2, 2);
    do_moves(game, {{0, 0}, {0, 1}, {1, 0}});
    QCOMPARE(game.GetWinner(), Winner::no_winner);
    game.DoMove({1, 1});
    QCOMPARE(game.GetWinner(), Winner::draw);
    // Getting three in a row with the last move is no draw
    Game last_move(3, 1);
    do_moves(last_move, {{0, 0}, {1, 0}, {2, 0}});
    QCOMPARE(last_move.GetWinner(), Winner::draw);
  }

  /// Tests R3.6: Each of the three players can be a human or a computer
  void players_are_human_or_computer()
  {
    for (int i = 0; i != 8; ++i)
    {
      const std::bitset<3> is_human(i);
      QtMenuDialog menu;
      for (int player = 0; player != 3; ++player) select(menu, player, is_human[player]);
      QCOMPARE(menu.findChild<QtSelectPlayerWidget*>()->GetIsPlayerHuman(), is_human);
      click_button(menu, "&Start");
      const auto board = menu.findChild<QtConnectThreeWidget*>();
      for (int player = 0; player != 3; ++player)
      {
        QCOMPARE(board->IsComputerTurn(), !is_human[player]);
        // A human cannot do the move of a computer
        click(*board, player * 2, player);
        QCOMPARE(board->GetGame().GetSquare(player * 2, player) != Square::empty, is_human[player]);
        if (!is_human[player]) QTRY_VERIFY(PlayerToIndex(board->GetGame().GetActivePlayer()) != player);
      }
    }
  }

  /// Tests R3.7: A computer wins when it can. Else, it prevents another player from winning
  void computer_plays_well()
  {
    // Red, blue and green all have two in a row, it is the turn of red
    Game game;
    do_moves(game, {{0, 0}, {0, 2}, {0, 4}, {1, 0}, {1, 2}, {1, 4}});
    const Move red{game.SuggestMove(all_humans)};
    QCOMPARE(red.x, 2);
    QCOMPARE(red.y, 0);
    // When red cannot win, it prevents blue from winning, as that is the next player
    Game two;
    do_moves(two, {{0, 0}, {0, 2}, {0, 4}, {10, 7}, {1, 2}, {1, 4}});
    QCOMPARE(two.SuggestMove(all_humans).y, 2);
    QCOMPARE(two.SuggestMove(all_computers).y, 2);
    // Except when green is the only human
    QCOMPARE(two.SuggestMove(std::bitset<3>("100")).y, 4);
    // Also when there is a gap, and at the bottom of the board
    Game gap;
    do_moves(gap, {{0, 0}, {5, 5}, {0, 4}, {10, 7}, {5, 7}, {12, 4}});
    QCOMPARE(gap.SuggestMove(all_humans).x, 5);
    QCOMPARE(gap.SuggestMove(all_humans).y, 6);
  }

  /// Tests R3.8: Computers play a different game each time
  void computers_play_different_games()
  {
    const auto play = [](const unsigned int seed)
    {
      std::srand(seed);
      Game game;
      while (game.GetWinner() == Winner::no_winner) game.DoMove(game.SuggestMove(all_computers));
      std::ostringstream s;
      s << game;
      return s.str();
    };
    std::set<std::string> games;
    for (unsigned int seed = 0; seed != 10; ++seed) games.insert(play(seed));
    QVERIFY(games.size() > 5);
    // The seed is the time
    for (const QString filename: { "main.cpp", "qtmain.cpp" }) QVERIFY(read(filename).contains("std::srand(static_cast<unsigned int>(std::time(nullptr)));"));
  }

  /// Tests R4.1: The game starts with a menu, in which the user selects which players are human
  void game_starts_with_a_menu()
  {
    QVERIFY(read("qtmain.cpp").contains("QtMenuDialog w;"));
    QtMenuDialog menu;
    menu.show();
    QStringList buttons;
    for (const QPushButton * const button: menu.findChildren<QPushButton*>()) buttons << button->text().remove('&');
    QCOMPARE(buttons, QStringList({ "Start", "About", "Quit" }));
    QtSelectPlayerWidget& players{*menu.findChild<QtSelectPlayerWidget*>()};
    const auto get = [&players](const int x, const int y)
    {
      return players.grab(QRect(x * 50, y * 50, 50, 50)).toImage().convertToFormat(QImage::Format_RGB32);
    };
    QCOMPARE(get(0, 1), get_sprite("Player2"));
    QCOMPARE(get(1, 1), get_sprite("ComputerGrey"));
    select(menu, 1, false);
    QCOMPARE(get(0, 1), get_sprite("Player2Grey"));
    QCOMPARE(get(1, 1), get_sprite("Computer2"));
    click_button(menu, "&Quit");
    QVERIFY(!menu.isVisible());
  }

  /// Tests R4.2: Each player has a color and a symbol: a red circle, a blue triangle and a green square
  void players_have_a_color_and_a_symbol()
  {
    QtConnectThreeWidget board(all_humans);
    for (int i = 0; i != 3; ++i) click(board, i, 0);
    QCOMPARE(get_square(board, 3, 0), get_sprite("Empty"));
    const std::array<QColor, 3> colors{QColor(255, 0, 0), QColor(0, 0, 255), QColor(0, 255, 0)};
    for (int i = 0; i != 3; ++i)
    {
      const QImage image{get_square(board, i, 0)};
      QCOMPARE(image, get_sprite("Player" + QString::number(i + 1)));
      QCOMPARE(image.pixelColor(25, 25), colors[i]);
    }
  }

  /// Tests R4.3: The game shows whose turn it is: the symbols of the other players are grey
  void game_shows_whose_turn_it_is()
  {
    const QtGameDialog d(all_humans);
    for (int turn = 0; turn != 4; ++turn)
    {
      for (int i = 0; i != 3; ++i)
      {
        const QString number{QString::number(i + 1)};
        QCOMPARE(get_image(d, "label_player" + number), get_sprite("Player" + number + (i == turn % 3 ? "" : "Grey")));
      }
      click(*d.findChild<QtConnectThreeWidget*>(), turn * 2, 0);
    }
  }

  /// Tests R4.4: At the end, the game shows who has won, or that it is a draw. After that, the menu is shown again
  void game_shows_who_has_won()
  {
    QtMenuDialog menu;
    menu.show();
    click_button(menu, "&Start");
    QVERIFY(!menu.isVisible());
    const QPointer<QtGameDialog> game{menu.findChild<QtGameDialog*>()};
    QVERIFY(game->isVisible());
    for (const Move& move: red_wins) click(*game->findChild<QtConnectThreeWidget*>(), move.x, move.y);
    QtShowWinnerDialog * const winner{game->findChild<QtShowWinnerDialog*>()};
    QVERIFY(winner->isVisible());
    QCOMPARE(winner->findChild<QLabel*>("label_title")->text(), "Winner");
    QCOMPARE(get_image(*winner, "label_image"), get_sprite("Player1"));
    QTest::mouseClick(winner, Qt::LeftButton);
    QVERIFY(menu.isVisible());
    QTRY_VERIFY(game.isNull());

    const QtShowWinnerDialog draw(Winner::draw);
    QCOMPARE(draw.findChild<QLabel*>("label_title")->text(), "Draw");
    QCOMPARE(get_image(draw, "label_image"), get_sprite("Empty"));
  }

  /// Tests R4.5: 'About' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtMenuDialog menu;
    click_button(menu, "&About");
    const auto about = menu.findChild<QMessageBox*>();
    const QString version{QString::fromStdString(ribi::con3::MenuDialog().GetVersion())};
    QVERIFY(about->text().contains("Connect Three, version " + version));
    QVERIFY(about->text().contains("GPL 3.0"));
    QVERIFY(about->informativeText().contains("version 1.0: initial version"));
    QVERIFY(about->informativeText().contains("version " + version));
  }

  /// Tests R4.6: The symbols are simple geometric shapes, to prevent copyright issues
  void symbols_are_simple()
  {
    // A shape in black on one other color
    for (const QString name: { "Player1", "Player2", "Player3" })
    {
      const QImage image{get_sprite(name)};
      std::set<QRgb> colors;
      for (int y = 0; y != image.height(); ++y)
      {
        for (int x = 0; x != image.width(); ++x) colors.insert(image.pixel(x, y));
      }
      QCOMPARE(colors.size(), std::size_t(2));
      QCOMPARE(colors.count(qRgb(0, 0, 0)), std::size_t(1));
    }
  }

  /// Tests R4.7: The console version shows a game between three computers in the terminal
  void console_shows_a_game()
  {
    std::srand(42);
    const cout_catcher c;
    QCOMPARE(ribi::con3::MenuDialog().Execute({ "connect_three_console" }), 0);
    const QStringList boards{c.get().split("\n\n")};
    QVERIFY(boards.size() >= 7);
    QCOMPARE(boards[0].count('.'), (15 * 5) - 1);
    QCOMPARE(boards[2].count('1') + boards[2].count('2') + boards[2].count('3'), 3);
    QVERIFY(c.get().contains("won the game") || c.get().contains("ended in a draw"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/ConnectThree>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/ConnectThree\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("connect_three.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Connect Three has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("connect_three_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/connect_three.html\""));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/ConnectThree/connect_three.deb"));
    QVERIFY(read("debian/control").contains("Package: connect-three"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: connect_three_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 connect_three.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./connect_three_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/connect_three.css\""));
    const QString style{read("docs/stylesheets/connect_three.css")};
    for (const QString sprite: { "ConnectThreePlayer1.png", "ConnectThreePlayer2.png", "ConnectThreePlayer3.png", "ConnectThreeEmpty.png" })
    {
      QVERIFY2(read("ConnectThree.qrc").contains(sprite), qPrintable(sprite));
      QVERIFY2(style.contains("../sprites/" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/sprites/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
  }
};

QTEST_MAIN(connect_three_test)
#include "connect_three_test.moc"
