// The test of each requirement of Boenken, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>

#include <QComboBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>

#include "qtboenkenarenadialog.h"
#include "qtboenkencontrolsdialog.h"
#include "qtboenkengame.h"
#include "qtboenkenmaindialog.h"
#include "qtboenkenmenudialog.h"
#include "qtboenkenpresskeydialog.h"
#include "qtboenkenspriteball.h"
#include "qtboenkenspritenonmoving.h"
#include "qtboenkenspriteplayer.h"

using namespace ribi::bnkn;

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
  const QStringList lines{read("boenken_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "boenken_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// The default arena
ArenaSettings create_arena() { return QtArenaDialog().GetSettings(); }

Game create_game()
{
  const ArenaSettings a{create_arena()};
  return Game(a, QtControlsDialog().GetControls(), CreatePlayers(a), CreateBalls(a), CreateObstacles(a));
}

/// Get what the arena looks like
QImage draw(const Game& game)
{
  QImage image(game.getWidth(), game.getHeight(), QImage::Format_RGB32);
  image.fill(Qt::black);
  QPainter painter(&image);
  painter.setPen(QPen(Qt::white, 3));
  game.drawPlayers(painter);
  return image;
}

/// The middle of all pixels with this color, for example mostly red
template <class F> QPointF find_middle(const QImage& image, const F& has_color)
{
  double sum_x{0.0};
  double sum_y{0.0};
  int n{0};
  for (int y = 0; y != image.height(); ++y)
  {
    for (int x = 0; x != image.width(); ++x)
    {
      if (!has_color(image.pixelColor(x, y))) continue;
      sum_x += x;
      sum_y += y;
      ++n;
    }
  }
  if (n == 0) throw std::runtime_error("Color not found");
  return {sum_x / n, sum_y / n};
}

bool is_red(const QColor& c) { return c.red() > 50 && c.green() < 50 && c.blue() < 50; }
bool is_blue(const QColor& c) { return c.blue() > 50 && c.green() < 50 && c.red() < 50; }
bool is_green(const QColor& c) { return c.green() > 50 && c.red() < 50 && c.blue() < 50; }

/// Counts the timer events of all objects
class timer_counter : public QObject
{
public:
  int m_n_events{0};
  bool eventFilter(QObject *, QEvent * event) override
  {
    if (event->type() == QEvent::Timer) ++m_n_events;
    return false;
  }
};

/// Close the window of the game, as a player does
void close_game(QtMenuDialog& menu)
{
  QTest::keyClick(menu.findChild<QtMainDialog*>(), Qt::Key_Escape);
}

} // namespace

class boenken_test : public QObject
{
  Q_OBJECT

private slots:

  void version_is_known()
  {
    QVERIFY(!GetVersion().empty());
    QVERIFY(!GetVersionHistory().empty());
  }

  void menu_dialog_can_be_shown()
  {
    QtMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
  }

  void game_can_be_created()
  {
    const Game g{create_game()};
    Q_UNUSED(g);
  }

  void game_can_be_played()
  {
    QtMainDialog d(create_game());
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    const std::vector<Qt::Key> keys = {
      Qt::Key_Left, Qt::Key_Right, Qt::Key_Up, Qt::Key_Down,
      Qt::Key_A, Qt::Key_D, Qt::Key_W, Qt::Key_S,
      Qt::Key_Space, Qt::Key_Return
    };
    for (int i = 0; i != 10; ++i)
    {
      for (const auto key: keys)
      {
        QTest::keyPress(&d, key);
        QTest::qWait(20);
        QTest::keyRelease(&d, key);
      }
    }
    QTest::qWait(1000);
    QVERIFY(d.isVisible());
  }

  void all_arena_settings_give_a_playable_game()
  {
    QtArenaDialog arena;
    const QtControlsDialog controls;
    const std::vector<QString> names = { "box_screen_size", "box_nballs", "box_obstacles", "box_formation", "box_friction" };
    for (const QString& name: names)
    {
      QComboBox * const box{arena.findChild<QComboBox*>(name)};
      QVERIFY(box);
      for (int i = 0; i != box->count(); ++i)
      {
        box->setCurrentIndex(i);
        const ArenaSettings a{arena.GetSettings()};
        Game g(a, controls.GetControls(), CreatePlayers(a), CreateBalls(a), CreateObstacles(a));
        for (int t = 0; t != 10; ++t) g.tick();
      }
      box->setCurrentIndex(0);
    }
    arena.findChild<QComboBox*>("box_screen_size")->setCurrentIndex(1);
    QCOMPARE(arena.GetScreenSize(), std::make_pair(640, 400));
  }

  void ball_bounces_off_walls_and_scores_in_goals()
  {
    SpriteBall::SetGoalPoles(100.0, 300.0);
    SpriteBall::ResetScore();
    SpriteMoving::SetFriction(1.0);
    SpriteBall b(100.0, 200.0, 32);
    b.setArenaSize(640, 400);
    //Into the left goal
    b.SetSpeed(-200.0, 0.0);
    b.Move();
    QCOMPARE(b.getX(), 0.0);
    QVERIFY(b.GetDeltaX() > 0.0);
    QCOMPARE(SpriteBall::GetScore(), std::make_pair(0, 1));
    //Into the right goal
    b.SetSpeed(1000.0, 0.0);
    b.Move();
    QCOMPARE(b.getX(), 640.0 - 32.0);
    QVERIFY(b.GetDeltaX() < 0.0);
    QCOMPARE(SpriteBall::GetScore(), std::make_pair(1, 1));
    //Up and down, next to the goals
    b.SetSpeed(0.0, -1000.0);
    b.Move();
    QCOMPARE(b.getY(), 0.0);
    QVERIFY(b.GetDeltaY() > 0.0);
    b.SetSpeed(-1000.0, 1000.0);
    b.Move();
    QCOMPARE(b.getY(), 400.0 - 32.0);
    QVERIFY(b.GetDeltaY() < 0.0);
    b.SetSpeed(1000.0, 0.0);
    b.Move();
    QCOMPARE(SpriteBall::GetScore(), std::make_pair(1, 1));
    SpriteBall::ResetScore();
  }

  void player_bounces_off_walls()
  {
    SpriteMoving::SetFriction(1.0);
    SpritePlayer p(100.0, 100.0, 0.0, 32, 255, 0, 0);
    p.setArenaSize(640, 400);
    p.SetSpeed(-1000.0, -1000.0);
    p.Move();
    QCOMPARE(p.getX(), 0.0);
    QCOMPARE(p.getY(), 0.0);
    p.SetSpeed(1000.0, 1000.0);
    p.Move();
    QCOMPARE(p.getX(), 640.0 - 32.0);
    QCOMPARE(p.getY(), 400.0 - 32.0);
    QVERIFY(p.GetDeltaX() < 0.0);
    QVERIFY(p.GetDeltaY() < 0.0);
  }

  void moving_sprites_bounce_off_each_other()
  {
    SpriteMoving::SetFriction(1.0);
    std::vector<SpriteBall> balls = { SpriteBall(100.0, 100.0, 32), SpriteBall(120.0, 100.0, 32) };
    for (auto& b: balls) b.setArenaSize(640, 400);
    balls[0].SetSpeed(1.0, 0.0);
    balls[1].SetSpeed(0.0, 0.0);
    SpriteMoving * const p1{std::max<SpriteMoving*>(&balls[0], &balls[1])};
    SpriteMoving * const p2{std::min<SpriteMoving*>(&balls[0], &balls[1])};
    SpriteMoving::Collision(p1, p2);
    //The balls move apart
    QVERIFY(balls[1].getX() - balls[0].getX() > 20.0);
  }

  void moving_sprite_bounces_off_obstacle()
  {
    SpriteMoving::SetFriction(1.0);
    const SpriteNonMoving obstacle(100.0, 100.0, 32);
    SpriteBall far_away(300.0, 300.0, 32);
    far_away.setArenaSize(640, 400);
    far_away.SetSpeed(1.0, 0.0);
    SpriteNonMoving::Collision(obstacle, far_away);
    QCOMPARE(far_away.GetDeltaX(), 1.0);
    SpriteBall b(120.0, 100.0, 32);
    b.setArenaSize(640, 400);
    b.SetSpeed(-1.0, 0.0);
    SpriteNonMoving::Collision(obstacle, b);
    QVERIFY(b.GetDeltaX() > 0.0);
  }

  void controls_can_be_changed()
  {
    QtControlsDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    const std::vector<QString> buttons = { "button_accelerate_1", "button_accelerate_2", "button_turn_1", "button_turn_2" };
    for (const QString& name: buttons)
    {
      QPushButton * const button{d.findChild<QPushButton*>(name)};
      QVERIFY(button);
      //Escape keeps the old key
      const QString before{button->text()};
      button->click();
      QtPressKeyDialog * press{d.findChild<QtPressKeyDialog*>()};
      QVERIFY(press);
      QTest::keyClick(press, Qt::Key_Escape);
      QCOMPARE(button->text(), before);
      QTest::qWait(1); //Deletes the closed dialog
      //Another key is used
      button->click();
      press = d.findChild<QtPressKeyDialog*>();
      QVERIFY(press);
      QTest::keyClick(press, Qt::Key_F5);
      QCOMPARE(button->text(), QString("F5"));
      QTest::qWait(1);
    }
  }

  void menu_buttons_show_dialogs()
  {
    QtMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    for (const QString name: { "button_set_controls", "button_set_players", "button_set_arena" })
    {
      d.findChild<QPushButton*>(name)->click();
      QVERIFY(!d.isVisible());
      for (ribi::QtHideAndShowDialog * const c: d.findChildren<ribi::QtHideAndShowDialog*>())
      {
        if (c->isVisible()) QTest::keyClick(c, Qt::Key_Escape);
      }
      QVERIFY(d.isVisible());
    }
    d.findChild<QPushButton*>("button_start")->click();
    QtMainDialog * const game{d.findChild<QtMainDialog*>()};
    QVERIFY(game);
    QTest::keyClick(game, Qt::Key_Escape);
    QVERIFY(d.isVisible());
    d.findChild<QPushButton*>("button_about")->click();
    QMessageBox * const box{d.findChild<QMessageBox*>()};
    QVERIFY(box);
    box->close();
    QTest::keyClick(&d, Qt::Key_A); //Other keys are ignored
    QVERIFY(d.isVisible());
    d.findChild<QPushButton*>("button_quit")->click();
    QVERIFY(!d.isVisible());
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
      R"(^(https://github\.com/richelbilderbeek/Boenken/(blob/main/boenken_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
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

  /// Tests R2.1: Boenken is a two-player game that is a mix between soccer and billiards
  void game_is_a_mix_of_soccer_and_billiards()
  {
    QVERIFY(read("docs/README.md").contains("Boenken is a two-player game that is a mix between soccer and billiards"));
    QCOMPARE(CreatePlayers(create_arena()).size(), std::size_t(2));
  }

  /// Tests R2.2: Getting the ball in the goal of the other player gives one point
  void ball_in_goal_gives_a_point()
  {
    const Game game{create_game()}; // Sets the goals
    SpriteBall ball(300.0, 200.0);
    QCOMPARE(game.GetScore(), std::make_pair(0, 0));
    // Red is at the left, so scores at the right
    ball.SetSpeed(1000.0, 0.0);
    ball.Move();
    QCOMPARE(game.GetScore(), std::make_pair(1, 0));
    ball.SetSpeed(-1000.0, 0.0);
    ball.Move();
    QCOMPARE(game.GetScore(), std::make_pair(1, 1));
    // Next to a goal
    SpriteBall missed(300.0, 10.0);
    for (const double speed: {-1000.0, 1000.0})
    {
      missed.SetSpeed(speed, 0.0);
      missed.Move();
    }
    QCOMPARE(game.GetScore(), std::make_pair(1, 1));
  }

  /// Tests R2.3: Each player has two keys: one to accelerate and one to turn right
  void players_have_two_keys_each()
  {
    const Controls c{QtControlsDialog().GetControls()};
    QCOMPARE(c.m_keys_accel.size(), std::size_t(2));
    QCOMPARE(c.m_keys_turn.size(), std::size_t(2));
    const std::set<int> keys{c.m_keys_accel[0], c.m_keys_accel[1], c.m_keys_turn[0], c.m_keys_turn[1]};
    QCOMPARE(keys.size(), std::size_t(4));
  }

  /// Tests R3.1: Red accelerates with W and turns with D, blue does so with Up and Right
  void players_have_default_keys()
  {
    Game game{create_game()};
    const QImage before{draw(game)};
    game.pressKey(Qt::Key_X);
    QCOMPARE(draw(game), before);
    // Turning only changes the line of a player
    game.pressKey(Qt::Key_D);
    QImage changed{draw(game)};
    QVERIFY(changed.copy(0, 0, 320, 400) != before.copy(0, 0, 320, 400));
    QCOMPARE(changed.copy(320, 0, 320, 400), before.copy(320, 0, 320, 400));
    game.pressKey(Qt::Key_Right);
    QVERIFY(draw(game).copy(320, 0, 320, 400) != before.copy(320, 0, 320, 400));

    Game other{create_game()};
    other.pressKey(Qt::Key_W);
    for (int i = 0; i != 5; ++i) other.tick();
    QVERIFY(find_middle(draw(other), is_red) != find_middle(before, is_red));
    QCOMPARE(find_middle(draw(other), is_blue), find_middle(before, is_blue));
    other.pressKey(Qt::Key_Up);
    for (int i = 0; i != 5; ++i) other.tick();
    QVERIFY(find_middle(draw(other), is_blue) != find_middle(before, is_blue));
  }

  /// Tests R3.2: Accelerating changes the speed by 1 pixel per step, in the direction the player looks at
  void accelerating_changes_the_speed()
  {
    for (int hour = 0; hour != 12; ++hour)
    {
      const double angle{hour * pi() / 6.0};
      SpritePlayer p(300.0, 200.0, angle, 32, 255, 0, 0);
      for (int i = 1; i != 5; ++i)
      {
        p.Accelerate();
        QVERIFY(std::abs(p.CalcImpulseSpeed() - i) < 0.0001);
        QVERIFY(std::abs(p.GetDeltaX() - (i * std::sin(angle))) < 0.0001);
        QVERIFY(std::abs(p.GetDeltaY() + (i * std::cos(angle))) < 0.0001);
      }
    }
  }

  /// Tests R3.3: Turning right is done by 18 degrees at a time, without changing where the player is moving to
  void turning_is_done_by_18_degrees()
  {
    SpritePlayer p(300.0, 200.0, 0.0, 32, 255, 0, 0);
    p.SetSpeed(3.0, 4.0);
    p.TurnRight();
    QVERIFY(std::abs((p.GetAngle() * 180.0 / pi()) - 18.0) < 0.0001);
    QCOMPARE(p.GetDeltaX(), 3.0);
    QCOMPARE(p.GetDeltaY(), 4.0);
  }

  /// Tests R3.4: The players and the ball bounce off each other in a perfectly elastic collision
  void collisions_are_perfectly_elastic()
  {
    for (int i = 0; i != 100; ++i)
    {
      const double collision_angle{i * 0.1};
      double angle_1{i * 0.3};
      double speed_1{1.0 + (i % 7)};
      double angle_2{i * 0.7};
      double speed_2{i % 5 * 1.0};
      // Impulse and energy are kept
      const double x{(std::sin(angle_1) * speed_1) + (std::sin(angle_2) * speed_2)};
      const double y{(std::cos(angle_1) * speed_1) + (std::cos(angle_2) * speed_2)};
      const double energy{(speed_1 * speed_1) + (speed_2 * speed_2)};
      DoPerfectElasticCollision(collision_angle, angle_1, speed_1, angle_2, speed_2);
      QVERIFY(std::abs((std::sin(angle_1) * speed_1) + (std::sin(angle_2) * speed_2) - x) < 0.0001);
      QVERIFY(std::abs((std::cos(angle_1) * speed_1) + (std::cos(angle_2) * speed_2) - y) < 0.0001);
      QVERIFY(std::abs((speed_1 * speed_1) + (speed_2 * speed_2) - energy) < 0.0001);
    }
  }

  /// Tests R3.5: The players and the ball always are completely within the arena
  void all_stay_within_the_arena()
  {
    const Game game{create_game()}; // Sets the size of the arena
    SpriteMoving::SetFriction(1.0);
    const QRectF arena(0.0, 0.0, game.getWidth(), game.getHeight());
    SpriteBall ball(300.0, 200.0);
    SpritePlayer player(300.0, 200.0, 0.0, 32, 255, 0, 0);
    ball.SetSpeed(37.0, 23.0);
    player.SetSpeed(-31.0, 29.0);
    const std::vector<SpriteMoving*> sprites{&ball, &player};
    for (int i = 0; i != 1000; ++i)
    {
      for (SpriteMoving * const s: sprites)
      {
        const double speed{s->CalcImpulseSpeed()};
        s->Move();
        QVERIFY(arena.contains(QRectF(s->getX(), s->getY(), s->GetSize(), s->GetSize())));
        QVERIFY(std::abs(s->CalcImpulseSpeed() - speed) < 0.0001);
      }
    }
  }

  /// Tests R3.6: The goalposts do not move, the players and the ball bounce off these
  void goalposts_do_not_move()
  {
    const Game game{create_game()};
    SpriteMoving::SetFriction(1.0);
    for (const SpriteNonMoving& post: CreateObstacles(create_arena()))
    {
      SpriteBall ball(post.getX(), post.getY() - 30.0);
      ball.SetSpeed(0.0, 5.0);
      const double y{post.getY()};
      SpriteNonMoving::Collision(post, ball);
      QVERIFY(ball.GetDeltaY() < 0.0);
      QCOMPARE(post.getY(), y);
    }
  }

  /// Tests R3.7: The friction determines which part of the speed is lost in each step
  void friction_slows_down()
  {
    QtArenaDialog arena;
    QComboBox * const box{arena.findChild<QComboBox*>("box_friction")};
    const std::vector<std::pair<QString, double>> expected{{"None", 100.0}, {"Low", 99.9}, {"Medium", 99.0}};
    QCOMPARE(box->count(), static_cast<int>(expected.size()));
    for (const auto& e: expected)
    {
      box->setCurrentText(e.first);
      QCOMPARE(box->currentText(), e.first);
      SpriteMoving::SetFriction(arena.GetFriction());
      Sprite::setArenaSize(640, 400);
      SpriteBall ball(100.0, 100.0);
      ball.SetSpeed(100.0, 0.0);
      ball.Move();
      QVERIFY(std::abs(ball.GetDeltaX() - e.second) < 0.0001);
    }
  }

  /// Tests R3.8: Time passes in the game in steps of 20 milliseconds, starting after one second
  void time_passes_in_steps_of_20_milliseconds()
  {
    QtMainDialog d(create_game());
    timer_counter counter;
    for (QTimer * const timer: d.findChildren<QTimer*>()) timer->installEventFilter(&counter);
    QElapsedTimer stopwatch;
    stopwatch.start();
    QTRY_VERIFY_WITH_TIMEOUT(counter.m_n_events >= 1, 10000);
    QVERIFY(stopwatch.elapsed() >= 900);
    stopwatch.restart();
    counter.m_n_events = 0;
    QTRY_VERIFY_WITH_TIMEOUT(counter.m_n_events >= 50, 20000);
    // A slow computer may take longer. Never shorter, except that Qt rounds the time a bit
    QVERIFY2(stopwatch.elapsed() >= 45 * 20, qPrintable(QString::number(stopwatch.elapsed())));
    std::set<int> intervals;
    for (const QTimer * const timer: d.findChildren<QTimer*>()) intervals.insert(timer->interval());
    QCOMPARE(intervals, (std::set<int>{20, 1000}));
  }

  /// Tests R4.1: The game starts with a menu
  void menu_has_buttons()
  {
    const QtMenuDialog d;
    QStringList texts;
    for (const QPushButton * const button: d.findChildren<QPushButton*>())
    {
      if (button->window() == &d) texts << button->text().remove('&');
    }
    for (const QString text: { "Set controls", "Set players", "Set arena", "Start game", "About", "Quit" })
    {
      QVERIFY2(texts.contains(text), qPrintable(text));
    }
  }

  /// Tests R4.2: When the players leave the game by pressing Escape, the menu is shown again
  void menu_is_shown_after_the_game()
  {
    QtMenuDialog menu;
    menu.show();
    menu.findChild<QPushButton*>("button_start")->click();
    QVERIFY(!menu.isVisible());
    QVERIFY(menu.findChild<QtMainDialog*>()->isVisible());
    close_game(menu);
    QVERIFY(menu.isVisible());
  }

  /// Tests R4.3: 'About' shows the version of the game, its history and its license
  void about_shows_version_history_and_license()
  {
    QtMenuDialog menu;
    menu.show();
    menu.findChild<QPushButton*>("button_about")->click();
    QMessageBox * const box{menu.findChild<QMessageBox*>()};
    QVERIFY(box->text().contains("version " + QString::fromStdString(GetVersion())));
    QVERIFY(box->text().contains("GPL-3.0"));
    QVERIFY(box->detailedText().contains("2007-10-18: version 1.0"));
    QVERIFY(box->detailedText().contains(": version " + QString::fromStdString(GetVersion()) + ":"));
    box->close();
  }

  /// Tests R4.4: The arena is black, with a red and a blue player, green balls and white goalposts
  void arena_has_players_balls_and_goalposts()
  {
    QtMainDialog d(create_game());
    const QImage image{d.grab().toImage()};
    const QColor corner{image.pixelColor(320, 2)};
    QVERIFY(corner.red() < 5 && corner.green() < 5 && corner.blue() < 5);
    QVERIFY(find_middle(image, is_red).x() < 320.0);
    QVERIFY(find_middle(image, is_blue).x() > 320.0);
    QVERIFY(std::abs(find_middle(image, is_green).x() - 320.0) < 2.0);
    for (const SpriteNonMoving& post: CreateObstacles(create_arena()))
    {
      const QColor edge{image.pixelColor(post.getX() + 16, post.getY() + 1)};
      QVERIFY(edge.red() > 200 && edge.red() == edge.green() && edge.red() == edge.blue());
    }
  }

  /// Tests R4.5: A line shows in which direction a player looks
  void line_shows_the_direction()
  {
    QImage image(100, 100, QImage::Format_RGB32);
    image.fill(Qt::black);
    QPainter painter(&image);
    painter.setPen(QPen(Qt::white, 3));
    SpritePlayer(0.0, 0.0, 0.5 * pi(), 100, 255, 0, 0).Draw(painter);
    painter.end();
    QCOMPARE(image.pixelColor(90, 50), QColor(Qt::white));
    QVERIFY(image.pixelColor(10, 50) != QColor(Qt::white));
    QVERIFY(image.pixelColor(50, 10) != QColor(Qt::white));
    QVERIFY(image.pixelColor(50, 90) != QColor(Qt::white));
  }

  /// Tests R4.6: The arena shows the score of both players
  void arena_shows_the_score()
  {
    QtMainDialog d(create_game());
    const QRect left(120, 0, 80, 20);
    const QRect right(440, 0, 80, 20);
    const QImage before{d.grab().toImage()};
    SpriteBall ball(300.0, 200.0);
    ball.SetSpeed(1000.0, 0.0);
    ball.Move();
    const QImage red_scored{d.grab().toImage()};
    QVERIFY(red_scored.copy(left) != before.copy(left));
    QCOMPARE(red_scored.copy(right), before.copy(right));
    ball.SetSpeed(-1000.0, 0.0);
    ball.Move();
    QVERIFY(d.grab().toImage().copy(right) != before.copy(right));
    SpriteBall::ResetScore();
  }

  /// Tests R4.7: The keys of the players can be changed in the menu
  void keys_can_be_changed()
  {
    QtControlsDialog d;
    d.findChild<QPushButton*>("button_accelerate_1")->click();
    QTest::keyClick(d.findChild<QtPressKeyDialog*>(), Qt::Key_F5);
    QCOMPARE(d.GetControls().m_keys_accel, (std::vector<int>{Qt::Key_F5, Qt::Key_Up}));
  }

  /// Tests R4.8: The arena can be changed in the menu
  void arena_can_be_changed()
  {
    QtArenaDialog d;
    std::set<std::pair<int, int>> sizes;
    std::set<int> n_balls;
    std::set<int> n_obstacles;
    std::set<Formation> formations;
    std::set<double> frictions;
    for (QComboBox * const box: d.findChildren<QComboBox*>())
    {
      for (int i = 0; i != box->count(); ++i)
      {
        box->setCurrentIndex(i);
        const ArenaSettings a{d.GetSettings()};
        sizes.insert(a.screen_size);
        n_balls.insert(static_cast<int>(CreateBalls(a).size()));
        n_obstacles.insert(static_cast<int>(CreateObstacles(a).size()));
        formations.insert(a.formation);
        frictions.insert(a.friction);
      }
    }
    QCOMPARE(sizes.size(), std::size_t(2));
    QCOMPARE(n_balls, (std::set<int>{1, 2}));
    // Including the four goalposts
    QCOMPARE(n_obstacles, (std::set<int>{4, 6}));
    QCOMPARE(formations.size(), std::size_t(3));
    QCOMPARE(frictions.size(), std::size_t(3));
  }

  /// Tests R4.9: The balls, players and goalposts are drawn by the game itself
  void game_draws_its_own_balls()
  {
    // A globe: dark in the middle and with the color at the edge
    const QImage image{SpriteBall(0.0, 0.0, 100, 0, 255, 0).GetPixmap().toImage()};
    QVERIFY(image.pixelColor(50, 50).green() < 10);
    QVERIFY(image.pixelColor(50, 25).green() > 100 && image.pixelColor(50, 25).green() < 150);
    QVERIFY(image.pixelColor(50, 2).green() > 230);
    QCOMPARE(image.pixelColor(0, 0).alpha(), 0);
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/Boenken>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/Boenken\""));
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
    QVERIFY(read("Boenken.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Boenken has a 100% code coverage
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
    QVERIFY(read("docs/README.md").contains("boenken_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/boenken.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/boenken"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/Boenken/boenken.deb"));
    QVERIFY(read("debian/control").contains("Package: boenken"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: boenken_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 Boenken.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./boenken_test"));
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

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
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
    QVERIFY(read("zensical.toml").contains("\"stylesheets/boenken.css\""));
    const QString style{read("docs/stylesheets/boenken.css")};
    // The gradient is that of the menu
    for (const QString color: { "#FF9090", "#9090FF" })
    {
      QVERIFY2(read("qtmain.cpp").contains(color), qPrintable(color));
      QVERIFY2(style.contains(color), qPrintable(color));
    }
    for (const QString sprite: { "PlayerRed.png", "PlayerBlue.png", "Human.png" })
    {
      QVERIFY2(read("Boenken.qrc").contains(sprite), qPrintable(sprite));
      QVERIFY2(style.contains("../sprites/" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/sprites/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
  }
};

QTEST_MAIN(boenken_test)
#include "boenken_test.moc"
