#include "GameState.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr float PlayerSpeed = 4.0f;
constexpr float MaxStepSeconds = 0.05f;

// Test the closest point of this movement segment to the circle's center.
// This also catches short contacts between the segment endpoints.
bool touchesCircle(GameState::Point from, GameState::Point to,
                   GameState::Point center, float radius)
{
    const float dx = to.x - from.x;
    const float dz = to.z - from.z;
    const float lengthSquared = dx * dx + dz * dz;
    float along = 0.0f;
    if (lengthSquared > 0.0f) {
        const float projection = (center.x - from.x) * dx + (center.z - from.z) * dz;
        along = std::clamp(projection / lengthSquared, 0.0f, 1.0f);
    }
    const float offsetX = from.x + along * dx - center.x;
    const float offsetZ = from.z + along * dz - center.z;
    return offsetX * offsetX + offsetZ * offsetZ <= radius * radius;
}

} // namespace

void GameState::reset()
{
    m_player = Dock;
    m_collected.fill(false);
    m_phase = Phase::Playing;
}

void GameState::advance(float moveX, float moveZ, float seconds)
{
    if (m_phase != Phase::Playing || !std::isfinite(seconds) || seconds <= 0.0f
        || !std::isfinite(moveX) || !std::isfinite(moveZ)) {
        return;
    }

    moveX = std::clamp(moveX, -1.0f, 1.0f);
    moveZ = std::clamp(moveZ, -1.0f, 1.0f);
    const float inputLength = std::hypot(moveX, moveZ);
    const float step = PlayerSpeed * std::min(seconds, MaxStepSeconds)
                      / std::max(1.0f, inputLength);
    const float edge = ArenaHalfExtent - PlayerRadius;
    const Point previous = m_player;
    m_player.x = std::clamp(previous.x + moveX * step, -edge, edge);
    m_player.z = std::clamp(previous.z + moveZ * step, -edge, edge);

    for (const Hazard &hazard : Hazards) {
        if (touchesCircle(previous, m_player, hazard.position, hazard.radius + PlayerRadius)) {
            m_phase = Phase::Lost;
            return;
        }
    }

    for (std::size_t i = 0; i < Cargo.size(); ++i) {
        if (touchesCircle(previous, m_player, Cargo[i], CargoRadius + PlayerRadius))
            m_collected[i] = true;
    }

    if (cargoCount() == static_cast<int>(Cargo.size())
        && touchesCircle(previous, m_player, Dock, DockRadius)) {
        m_phase = Phase::Won;
    }
}

int GameState::cargoCount() const
{
    return static_cast<int>(std::count(m_collected.begin(), m_collected.end(), true));
}
