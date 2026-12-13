#pragma once
#include <cstdint>
#include <limits>

namespace esphome {
namespace lgap {
namespace telemetry {

// Empirical LGAP lookup: Saturday 2026-12-12 stable HA/LGMV comparisons,
// supplemented with stable Sunday samples before 06:00 UTC. Values for
// raw 166 are interpolated between 165 and 167; no extrapolation.
static constexpr float PIPE_34_159[] = {
    67.57f,66.58f,65.63f,64.71f,63.81f,62.93f,62.08f,61.24f,60.43f,59.64f,
    58.86f,58.11f,57.37f,56.64f,55.93f,55.23f,54.55f,53.88f,53.23f,52.58f,
    51.95f,51.32f,50.71f,50.11f,49.52f,48.93f,48.36f,47.79f,47.24f,46.69f,
    46.15f,45.61f,45.09f,44.57f,44.05f,43.54f,43.04f,42.55f,42.06f,41.58f,
    41.10f,40.62f,40.16f,39.69f,39.24f,38.78f,38.33f,37.89f,37.45f,37.01f,
    36.58f,36.15f,35.72f,35.30f,34.88f,34.47f,34.06f,33.65f,33.24f,32.84f,
    32.44f,32.05f,31.65f,31.26f,30.87f,30.49f,30.10f,29.72f,29.34f,28.96f,
    28.59f,28.22f,27.85f,27.48f,27.11f,26.74f,26.38f,26.02f,25.66f,25.30f,
    24.94f,24.59f,24.23f,23.88f,23.53f,23.18f,22.83f,22.48f,22.13f,21.79f,
    21.44f,21.10f,20.75f,20.41f,20.07f,19.73f,19.39f,19.05f,18.71f,18.37f,
    18.04f,17.70f,17.36f,17.03f,16.69f,16.36f,16.02f,15.69f,15.35f,15.02f,
    14.68f,14.35f,14.01f,13.68f,13.35f,13.01f,12.68f,12.34f,12.01f,11.67f,
    11.34f,11.00f,10.66f,10.33f,9.99f,9.65f
};
static constexpr float PIPE_164_170[] = {7.96f,7.61f,7.27f,6.93f,6.58f,6.24f,5.89f};
static_assert(sizeof(PIPE_34_159)/sizeof(float)==126, "Pipe table length");
static_assert(sizeof(PIPE_164_170)/sizeof(float)==7, "Pipe table length");

inline bool pipe_supported(uint8_t raw) {
    return (raw >= 34 && raw <= 159) || (raw >= 164 && raw <= 170) || raw == 180;
}
inline float pipe_temperature(uint8_t raw) {
    if (raw >= 34 && raw <= 159) return PIPE_34_159[raw-34];
    if (raw >= 164 && raw <= 170) return PIPE_164_170[raw-164];
    if (raw == 180) return 2.35f;
    // Preserve existing sensor availability for unvalidated bytes. Coverage
    // diagnostic explicitly identifies fallback. Not a calibrated conversion.
    return (192.0f - raw) / 3.0f;
}
inline uint8_t pipe_coverage(uint8_t in, uint8_t out) {
    return uint8_t(pipe_supported(in)) + uint8_t(pipe_supported(out));
}
inline bool room_supported(uint8_t raw) { return raw >= 123 && raw <= 158; }
inline float room_temperature(uint8_t raw) {
    if (room_supported(raw)) return 62.43050088f - 0.32558893f * raw;
    // Read-only diagnostic: do not publish an uncalibrated precise value.
    return std::numeric_limits<float>::quiet_NaN();
}
inline float reported_target(uint8_t flags, uint8_t target) {
    return 15.0f + (target & 0x0F) + ((flags & 0x80) ? 0.5f : 0.0f);
}
inline uint16_t eev_position(uint8_t low, uint8_t high) {
    return uint16_t(uint16_t(low) | (uint16_t(high) << 8));
}

}  // namespace telemetry
}  // namespace lgap
}  // namespace esphome
