#ifndef ORBITAL_COURIER_GAME_STATE_H
#define ORBITAL_COURIER_GAME_STATE_H

#include <array>

class GameState {
public:
    static constexpr float ArenaHalfExtent = 6.0f;
    static constexpr float DockRadius = 0.8f;
    static constexpr float PlayerRadius = 0.42f;
    static constexpr float CargoRadius = 0.48f;

    struct Point {
        float x;
        float z;
    };

    struct Hazard {
        Point position;
        float radius;
    };

    enum class Phase { Playing, Won, Lost };

    GameState() = default;

    void reset();
    // Axes are in [-1, 1]. Each call simulates at most 50 ms.
    void advance(float moveX, float moveZ, float seconds);
    int cargoCount() const;

    Point playerPosition() const { return m_player; }
    Point dockPosition() const { return Dock; }
    const std::array<Point, 3> &cargoPositions() const { return Cargo; }
    const std::array<bool, 3> &collectedCargo() const { return m_collected; }
    const std::array<Hazard, 3> &hazards() const { return Hazards; }
    Phase phase() const { return m_phase; }

private:
    static constexpr Point Dock{-4.6f, 4.6f};
    static constexpr std::array<Point, 3> Cargo{{
        {-4.6f, -4.6f},
        {4.6f, -4.6f},
        {4.6f, 4.6f},
    }};
    static constexpr std::array<Hazard, 3> Hazards{{
        {{0.0f, 0.0f}, 1.05f},
        {{-1.6f, 1.8f}, 0.85f},
        {{1.7f, -1.7f}, 0.95f},
    }};

    Point m_player = Dock;
    std::array<bool, 3> m_collected{};
    Phase m_phase = Phase::Playing;
};

#endif
