#pragma once

#include "core/HighScores.hpp"
#include "core/RoadLevel.hpp"
#include "core/SlopeLevel.hpp"

#include <vector>

namespace horace {

enum class GameState {
    Menu,
    Road,
    Slope,
    RunResults,
    EnterName,
    GameOver,
};

struct RunStats {
    int number = 0;
    int gatesPassed = 0;
    int gatesMissed = 0;
    int treesHit = 0;
    bool finished = false;
    bool skisBroken = false;
    int points = 0;
    int cashBonus = 0;
};

enum class GameEvent {
    Step,
    Crash,
    SkisRented,
    GatePassed,
    GateMissed,
    TreeHit,
    SkisBroken,
    Finished,
    GameOver,
    BonusMoney,
    Confirm,
    HighScoreAdded,
    DemoModeOn,
    DemoModeOff,
};

class Game {
public:
    static constexpr int kStartMoney   = 40;
    static constexpr int kSkiPrice     = 10;
    static constexpr int kAmbulanceFee = 10;
    static constexpr int kFinishBonus  = 100;
    static constexpr int kPointsForCash = 1000;
    static constexpr int kCashBonus    = 10;
    static constexpr int kGatePoints   = 10;
    static constexpr int kGatePenalty  = 10;

    static constexpr int   kDemoPresses  = 5;
    static constexpr float kDemoPressGap = 1.5f;

    Game();

    void pressDemoKey();
    bool isDemoMode() const { return demoMode_; }

    void confirm();

    void moveHorace(Direction dir);
    void setSteer(int dir);
    void setTuck(bool tuck);

    void update(float dt);

    void togglePause();
    bool isPaused() const { return paused_; }

    void finishRun(bool skisBroken);
    const RunStats& lastRun() const { return lastRun_; }

    HighScores& highScores() { return highScores_; }
    const HighScores& highScores() const { return highScores_; }

    void typeNameChar(char32_t c);
    const std::string& nameInput() const { return nameInput_; }
    int lastRank() const { return lastRank_; }

    GameState state() const { return state_; }
    int money() const { return money_; }
    int score() const { return score_; }
    int runsCompleted() const { return runsCompleted_; }
    int nextCashAt() const { return nextCashAt_; }

    std::vector<GameEvent> takeEvents();

    RoadLevel& road() { return road_; }
    const RoadLevel& road() const { return road_; }
    SlopeLevel& slope() { return slope_; }
    const SlopeLevel& slope() const { return slope_; }

private:
    void updateRoad(float dt);
    void updateSlope(float dt);
    void startSlope();
    void continueAfterResults();
    void payAmbulance();
    void rentSkis();
    void gameOver();
    void saveHighScore();
    void applyDemoMode(bool on);
    void addScore(int points);
    void emit(GameEvent event) { events_.push_back(event); }

    GameState state_ = GameState::Menu;
    int money_ = kStartMoney;
    int score_ = 0;
    int runsCompleted_ = 0;
    int nextCashAt_ = kPointsForCash;
    bool paused_ = false;
    unsigned nextCourseSeed_ = 1;
    RunStats run_;
    RunStats lastRun_;
    int runStartScore_ = 0;
    int runStartMoney_ = 0;
    HighScores highScores_;
    std::string nameInput_;
    int lastRank_ = -1;
    bool demoMode_ = false;
    int demoPresses_ = 0;
    float sinceDemoPress_ = 0.f;
    RoadLevel road_;
    SlopeLevel slope_;
    std::vector<GameEvent> events_;
};

}
