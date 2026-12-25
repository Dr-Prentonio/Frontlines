//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_RANDOMGEN_HPP
#define STRATEGIE_GAME_RANDOMGEN_HPP

#include <random>

namespace TOOLBOX::RANDOM {

    // |==============================|
    // |    Random float Generator    |
    // |==============================|

    float Float(float min, float max);

    // |============================|
    // |    Random int Generator    |
    // |============================|

    int Int(int min, int max);

    // |============================|
    // |    Random long Generator   |
    // |============================|

    int64_t Int64(int64_t min, int64_t max);

    // |================================|
    // |    Random boolean Generator    |
    // |================================|

    bool Bool(float normalizedProbability);
}

#endif //STRATEGIE_GAME_RANDOMGEN_HPP
