#ifndef PRICECONFIG_H
#define PRICECONFIG_H

/**
 * @class PriceConfig
 * @brief Utility class storing pricing constants used by room types.
 */
class PriceConfig {
public:
    static constexpr double BALCONY_FEE = 50.0;
    static constexpr double JACUZZI_FEE = 150.0;
    static constexpr double BUTLER_FEE = 200.0;
    static constexpr double VIEW_GARDEN_FEE = 30.0;
    static constexpr double VIEW_SEA_FEE = 100.0;
    static constexpr double VIEW_MOUNTAIN_FEE = 80.0;
private:
    PriceConfig() = delete;
};

#endif