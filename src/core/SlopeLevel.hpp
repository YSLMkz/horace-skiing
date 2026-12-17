#pragma once

#include "core/Rect.hpp"

#include <vector>

namespace horace {

struct Gate {
    float y = 0.f;
    float leftX = 0.f;
    float rightX = 0.f;
    bool resolved = false;
    bool passed = false;
};

struct Tree {
    Rect bounds;
    bool hit = false;
};

enum class SlopeEvent {
    PassedGate,
    MissedGate,
    HitTree,
    SkisBroken,
    Finished,
};

class SlopeLevel {
public:
    static constexpr float kWidth        = 800.f;
    static constexpr float kScreenHeight = 600.f;
    static constexpr float kSkierScreenY = 150.f;
    static constexpr float kSkierWidth   = 30.f;
    static constexpr float kSkierHeight  = 40.f;
    static constexpr float kDownSpeed    = 220.f;
    static constexpr float kTuckSpeed    = 380.f;
    static constexpr float kSideSpeed    = 260.f;
    static constexpr float kCrashTime    = 0.8f;
    static constexpr int   kMaxDamage    = 3;
    static constexpr float kGateWidth    = 160.f;
    static constexpr float kGateSpacing  = 450.f;
    static constexpr int   kGateCount    = 15;
    static constexpr float kTreeWidth    = 30.f;
    static constexpr float kTreeHeight   = 40.f;

    SlopeLevel();

    void startRun(unsigned seed);
    void startEmptyRun(float courseLength);
    void addGate(float y, float centerX);
    void addTree(float x, float y);

    void setSteer(int dir) { steer_ = dir; }
    void setTuck(bool tuck) { tuck_ = tuck; }
    int steer() const { return steer_; }

    std::vector<SlopeEvent> update(float dt);

    void setInvincible(bool on) { invincible_ = on; }
    bool isInvincible() const { return invincible_; }

    const Rect& skier() const { return skier_; }
    float cameraY() const { return skier_.y - kSkierScreenY; }
    const std::vector<Gate>& gates() const { return gates_; }
    const std::vector<Tree>& trees() const { return trees_; }
    float courseLength() const { return courseLength_; }
    int damage() const { return damage_; }
    bool isCrashed() const { return crashTimer_ > 0.f; }
    bool isOver() const { return over_; }

private:
    void resetSkier();
    void checkGates(float prevBottom, std::vector<SlopeEvent>& events);
    void checkTrees(std::vector<SlopeEvent>& events);

    Rect skier_;
    std::vector<Gate> gates_;
    std::vector<Tree> trees_;
    float courseLength_ = 0.f;
    int steer_ = 0;
    bool tuck_ = false;
    int damage_ = 0;
    float crashTimer_ = 0.f;
    bool over_ = false;
    bool invincible_ = false;
};

}
