#include "core/Game.hpp"

#include <utility>

namespace horace {

Game::Game() = default;

void Game::confirm() {
    switch (state_) {
    case GameState::Menu:
        state_ = GameState::Road;
        road_.startFromBottom();
        emit(GameEvent::Confirm);
        break;
    case GameState::RunResults:
        continueAfterResults();
        emit(GameEvent::Confirm);
        break;
    case GameState::EnterName:
        saveHighScore();
        emit(GameEvent::Confirm);
        break;
    case GameState::GameOver: {
        HighScores keep = std::move(highScores_);
        const bool demo = demoMode_;
        *this = Game();
        highScores_ = std::move(keep);
        applyDemoMode(demo);
        emit(GameEvent::Confirm);
        break;
    }
    case GameState::Road:
    case GameState::Slope:
        break;
    }
}

std::vector<GameEvent> Game::takeEvents() {
    return std::exchange(events_, {});
}

void Game::moveHorace(Direction dir) {
    if (state_ == GameState::Road && !paused_ && road_.moveHorace(dir)) {
        emit(GameEvent::Step);
    }
}

void Game::setSteer(int dir) {
    if (state_ == GameState::Slope) {
        slope_.setSteer(dir);
    }
}

void Game::setTuck(bool tuck) {
    if (state_ == GameState::Slope) {
        slope_.setTuck(tuck);
    }
}

void Game::togglePause() {
    if (state_ == GameState::Road || state_ == GameState::Slope) {
        paused_ = !paused_;
    }
}

void Game::addScore(int points) {
    score_ += points;
    if (score_ < 0) {
        score_ = 0;
    }
    while (score_ >= nextCashAt_) {
        money_ += kCashBonus;
        nextCashAt_ += kPointsForCash;
        emit(GameEvent::BonusMoney);
    }
}

void Game::pressDemoKey() {
    if (sinceDemoPress_ > kDemoPressGap) {
        demoPresses_ = 0;
    }
    sinceDemoPress_ = 0.f;
    if (++demoPresses_ < kDemoPresses) {
        return;
    }
    demoPresses_ = 0;
    applyDemoMode(!demoMode_);
    emit(demoMode_ ? GameEvent::DemoModeOn : GameEvent::DemoModeOff);
}

void Game::applyDemoMode(bool on) {
    demoMode_ = on;
    road_.setInvincible(on);
    slope_.setInvincible(on);
}

void Game::update(float dt) {
    sinceDemoPress_ += dt;
    if (paused_) {
        return;
    }
    switch (state_) {
    case GameState::Menu:
        road_.update(dt);
        break;
    case GameState::Road:
        updateRoad(dt);
        break;
    case GameState::Slope:
        updateSlope(dt);
        break;
    case GameState::RunResults:
    case GameState::EnterName:
    case GameState::GameOver:
        break;
    }
}

void Game::updateRoad(float dt) {
    switch (road_.update(dt)) {
    case RoadEvent::HitByCar:      emit(GameEvent::Crash); break;
    case RoadEvent::AmbulanceLeft: payAmbulance(); break;
    case RoadEvent::ReachedShop:   rentSkis();     break;
    case RoadEvent::ReachedSlope:  startSlope();   break;
    case RoadEvent::None:          break;
    }
}

void Game::updateSlope(float dt) {
    for (SlopeEvent event : slope_.update(dt)) {
        switch (event) {
        case SlopeEvent::PassedGate:
            ++run_.gatesPassed;
            emit(GameEvent::GatePassed);
            addScore(kGatePoints);
            break;
        case SlopeEvent::MissedGate:
            ++run_.gatesMissed;
            emit(GameEvent::GateMissed);
            addScore(-kGatePenalty);
            break;
        case SlopeEvent::HitTree:
            ++run_.treesHit;
            emit(GameEvent::TreeHit);
            break;
        case SlopeEvent::Finished:
            run_.finished = true;
            emit(GameEvent::Finished);
            addScore(kFinishBonus);
            finishRun(false);
            break;
        case SlopeEvent::SkisBroken:
            emit(GameEvent::SkisBroken);
            finishRun(true);
            break;
        }
    }
}

void Game::startSlope() {
    state_ = GameState::Slope;
    slope_.startRun(nextCourseSeed_++);
    run_ = RunStats{};
    runStartScore_ = score_;
    runStartMoney_ = money_;
}

void Game::finishRun(bool skisBroken) {
    if (state_ != GameState::Slope) {
        return;
    }
    ++runsCompleted_;
    run_.number = runsCompleted_;
    run_.skisBroken = skisBroken;
    run_.points = score_ - runStartScore_;
    run_.cashBonus = money_ - runStartMoney_;
    lastRun_ = run_;
    paused_ = false;
    state_ = GameState::RunResults;
}

void Game::continueAfterResults() {
    state_ = GameState::Road;
    road_.placeAtShop();
    if (!lastRun_.skisBroken) {
        road_.giveSkis();
    }
}

void Game::payAmbulance() {
    money_ -= kAmbulanceFee;
    if (money_ <= 0) {
        gameOver();
    }
}

void Game::rentSkis() {
    if (money_ < kSkiPrice) {
        gameOver();
        return;
    }
    money_ -= kSkiPrice;
    road_.giveSkis();
    emit(GameEvent::SkisRented);
}

void Game::gameOver() {
    money_ = 0;
    paused_ = false;
    lastRank_ = -1;
    state_ = highScores_.qualifies(score_) ? GameState::EnterName : GameState::GameOver;
    nameInput_.clear();
    emit(GameEvent::GameOver);
}

void Game::typeNameChar(char32_t c) {
    if (state_ != GameState::EnterName) {
        return;
    }
    if (c == 8) {
        utf8::popBack(nameInput_);
        return;
    }
    const bool latin = (c >= U'A' && c <= U'Z') || (c >= U'a' && c <= U'z');
    const bool digit = c >= U'0' && c <= U'9';
    const bool cyrillic = (c >= 0x0410 && c <= 0x044F) || c == 0x0401 || c == 0x0451;
    const bool other = c == U' ' || c == U'-' || c == U'_';
    if ((latin || digit || cyrillic || other) && utf8::length(nameInput_) < HighScores::kMaxNameLength) {
        utf8::append(nameInput_, c);
    }
}

void Game::saveHighScore() {
    lastRank_ = highScores_.add(ScoreEntry{nameInput_, score_, runsCompleted_});
    state_ = GameState::GameOver;
    emit(GameEvent::HighScoreAdded);
}

}
