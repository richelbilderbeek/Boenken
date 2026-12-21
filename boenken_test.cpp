// Tests for Boenken
//
// The tests play the game for a short while,
// so that the code coverage is measured.
// Run with: ./boenken_test
#include <QtTest>

#include <QComboBox>
#include <QMessageBox>
#include <QPushButton>

#include "qtboenkenarenadialog.h"
#include "qtboenkenpresskeydialog.h"
#include "qtboenkenspriteball.h"
#include "qtboenkenspritenonmoving.h"
#include "qtboenkenspriteplayer.h"
#include "qtboenkencontrolsdialog.h"
#include "qtboenkengame.h"
#include "qtboenkenmaindialog.h"
#include "qtboenkenmenudialog.h"

using namespace ribi::bnkn;

class boenken_test : public QObject
{
  Q_OBJECT

private:

  Game create_game()
  {
    const QtArenaDialog arena;
    const QtControlsDialog controls;
    const ArenaSettings a{arena.GetSettings()};
    const Controls c{controls.GetControls()};
    return Game(a, c, CreatePlayers(a), CreateBalls(a), CreateObstacles(a));
  }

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
};

QTEST_MAIN(boenken_test)
#include "boenken_test.moc"
