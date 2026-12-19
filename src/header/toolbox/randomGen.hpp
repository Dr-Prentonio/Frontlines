//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_RANDOMGEN_HPP
#define STRATEGIE_GAME_RANDOMGEN_HPP

#include <random>
#include <glm/glm.hpp>

namespace TOOLBOX::RANDOM {

    // |==============================|
    // |    Random float Generator    |
    // |==============================|

    inline float Float(const float min, const float max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution<float> dis(min, max);

        return dis(gen);
    }

    // |============================|
    // |    Random int Generator    |
    // |============================|

    inline int Int(const int min, const int max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution<float> dis(static_cast<float>(min), static_cast<float>(max));

        // give out a random int (rounded and castet from float to int)
        return static_cast<int>(glm::round(dis(gen)));
    }

    // |============================|
    // |    Random long Generator   |
    // |============================|

    inline int64_t Int64(const int64_t min, const int64_t max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_int_distribution<int64_t> dis(min, max);

        return dis(gen);
    }

    // |================================|
    // |    Random boolean Generator    |
    // |================================|

    inline bool Bool(const float normalizedProbability) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution dis(0.0f, 1.0f);

        return dis(gen) < normalizedProbability;
    }
}

#endif //STRATEGIE_GAME_RANDOMGEN_HPP
