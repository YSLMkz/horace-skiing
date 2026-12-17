#pragma once

#include "core/Ambulance.hpp"
#include "core/Car.hpp"
#include "core/Horace.hpp"
#include "core/Rect.hpp"

#include <random>
#include <vector>

namespace horace {

enum class RoadEvent {
    None,
    HitByCar,
    AmbulanceLeft,
    ReachedShop,
    ReachedSlope,
};

class RoadLevel {
public:
    static constexpr float kWidth  = 800.f;
    static constexpr float kHeight = 600.f;
    static constexpr float kCell   = 40.f;
    static constexpr int   kCarModels = 4;

    static constexpr int   kLaneCount       = 4;
    static constexpr int   kBaseCarsPerLane = 3;
    static constexpr int   kMaxCarsPerLane  = 5;
    static constexpr float kSpawnInterval   = 6.f;
    static constexpr float kCarWidth        = 2 * kCell;
    static constexpr float kCarGap          = kCell;

    static float laneY(int lane);
    static float laneSpeed(int lane);
    static int laneIndex(float y);

    RoadLevel();

    void startFromBottom();
    void placeAtShop();
    void giveSkis();

    bool moveHorace(Direction dir);
    RoadEvent update(float dt);

    bool hasSkis() const { return hasSkis_; }
    const Horace& horace() const { return horace_; }
    const std::vector<Car>& cars() const { return cars_; }
    const Rect& shop() const { return shop_; }
    const Ambulance& ambulance() const { return ambulance_; }
    bool isHoraceKnockedDown() const;
    bool isHoraceInAmbulance() const;

    void setInvincible(bool on) { invincible_ = on; }
    bool isInvincible() const { return invincible_; }

    float crossingTime() const { return crossingTime_; }

    bool trySpawnCar();
    bool tryChangeLane(size_t index);

    void clearCars() { cars_.clear(); }
    void addCar(const Car& car) { cars_.push_back(car); }

    static constexpr float kStartX     = kWidth / 2.f - kCell / 2.f;
    static constexpr float kBottomY    = kHeight - kCell;
    static constexpr float kShopHeight = 2 * kCell;
    static constexpr float kShopWidth  = 5 * kCell;
    static constexpr float kShopDoorY  = kShopHeight;

private:
    void respawnAfterHit();
    void resetTraffic();
    void startNewCrossing();
    void updateTraffic(float dt);
    int carsInLane(int lane) const;
    bool laneIsFreeNear(int lane, float x, const Car* except, float extraGap = 0.f) const;

    Horace horace_;
    std::vector<Car> cars_;
    Rect shop_;
    Ambulance ambulance_;
    bool hasSkis_ = false;
    bool invincible_ = false;

    float crossingTime_ = 0.f;
    float spawnTimer_ = kSpawnInterval;
    float laneChangeTimer_ = 2.f;
    int spawned_ = 0;
    std::mt19937 rng_{2024};
};

}
