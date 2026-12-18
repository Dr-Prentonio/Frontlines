//
// Created by Tobias on 14.12.26.
//

#include "../../header/dev/debugLogging.hpp"
#include "../../header/misc/generalClasses.hpp"
#include "../../header/map/advTerrain.hpp"
#include "../../header/toolbox/tomlHelpers.hpp"

int SDL::MAIN::INIT::readTerrainConfig() {

    // alias's
    namespace TOML = TOOLBOX::TOML::READ;
    namespace AT = ADV_TERRAIN;

    constexpr bool debugMode = true;

    toml::table file {};
    constexpr std::string_view path {"./config/terrain.toml"};

    try {
        file = toml::parse_file(path);
    }
    catch (std::exception& e) {
        LOG::ERR(e.what() + std::string(": ") + std::string(path));
        return -1;
    }

    //
    //  Dont replace fallback CUZ theyre just so the game starts,
    //  if settings get tweaked just ignore these
    //

    // general map infos
    {
        LOG::LOG_DUMPER("Started Reading Base Terrain Config", LOG::LogType::INFO);

        AT::mapSize             = TOML::ivec2(file, "general.mapSize", {1024, 512}, debugMode);
        AT::tileSize            = TOML::int32(file, "general.tileSize", 32, debugMode);
        AT::genericZoom         = TOML::float32(file, "general.genericZoom", 0.1, debugMode);
        AT::perlinNoiseScale    = TOML::float32(file, "general.perlinNoiseScale", 0.04, debugMode);

        LOG::LOG_DUMPER("Done Reading Base Terrain Config", LOG::LogType::INFO);
    }

    // lakes
    {
        namespace ATWL = AT::WATER::LAKE;

        LOG::LOG_DUMPER("Started Reading Lake Config", LOG::LogType::INFO);

        // water.lake.general
        ATWL::amountOfLakes = TOML::int32(file, "water.lake.general.amount", 20, debugMode);
        ATWL::sizeOfLake    = TOML::int32(file, "water.lake.general.size", 25, debugMode);

        // water.lake.shape
        ATWL::perlinScale    = TOML::float32(file, "water.lake.shape.perlinScale", 0.075, debugMode);
        ATWL::smoothness     = TOML::float32(file, "water.lake.shape.smoothness", 8.5, debugMode);
        ATWL::offset         = TOML::vec2(file, "water.lake.shape.rotationOffset", {0.85, 1.25}, debugMode);
        ATWL::randomizedSize = TOML::vec2(file, "water.lake.shape.sizeOffset", {0.85, 1.2}, debugMode);

        // water.lake.shore
        ATWL::shorelineWidth        = TOML::int32(file, "water.lake.shore.width", 5, debugMode);
        ATWL::shorelineMultiplier   = TOML::vec2(file, "water.lake.shore.multiplier", {0.1, 0.1}, debugMode);

        // water.lake.shallowWater
        ATWL::shallowWaterWidth      = TOML::int32(file, "water.lake.shallowWater.width", 10, debugMode);
        ATWL::shallowWaterMultiplier = TOML::vec2(file, "water.lake.shallowWater.multiplier", {0.8, 1.2}, debugMode);

        LOG::LOG_DUMPER("Done Reading Lake Config", LOG::LogType::INFO);
    }

    // ocean
    {
        namespace ATWO = AT::WATER::OCEAN;

        LOG::LOG_DUMPER("Started Reading Ocean Config", LOG::LogType::INFO);

        // water.ocean.general
        ATWO::amountOfOceans = TOML::int32(file, "water.ocean.general.amount", 3, debugMode);
        ATWO::sizeOfOcean    = TOML::int32(file, "water.ocean.general.size", 10, debugMode);

        // water.ocean.shape
        ATWO::perlinScale       = TOML::float32(file, "water.ocean.shape.perlinScale", 0.055, debugMode);
        ATWO::smoothness        = TOML::float32(file, "water.ocean.shape.smoothness", 10.5, debugMode);
        ATWO::randOffset        = TOML::vec2(file, "water.ocean.shape.rotationOffset", {0.2, 1.8}, debugMode);
        ATWO::randomizedSize    = TOML::vec2(file, "water.ocean.shape.sizeOffset", {0.8, 1.5}, debugMode);

        // water.ocean.shore
        ATWO::shorelineWidth        = TOML::int32(file, "water.ocean.shore.width", 6, debugMode);
        ATWO::shorelineMultiplier   = TOML::vec2(file, "water.ocean.shore.multiplier", {1, 1.2}, debugMode);

        // water.ocean.shallowWater
        ATWO::shallowWaterWidth      = TOML::int32(file, "water.ocean.shallowWater.width", 15, debugMode);
        ATWO::shallowWaterMultiplier = TOML::vec2(file, "water.ocean.shallowWater.multiplier", {0.8, 1.2}, debugMode);

        LOG::LOG_DUMPER("Done Reading Ocean Config", LOG::LogType::INFO);
    }

    // desert
    {
        namespace ATD = AT::DESERT;

        LOG::LOG_DUMPER("Started Reading Desert Config", LOG::LogType::INFO);

        // desert.general
        ATD::amountOfDeserts = TOML::int32(file, "desert.general.amount", 2, debugMode);
        ATD::sizeOfDesert    = TOML::int32(file, "desert.general.size", 60, debugMode);

        // desert.shape
        ATD::perlinScale    = TOML::float32(file, "desert.shape.perlinScale", 0.08, debugMode);
        ATD::smoothness     = TOML::float32(file, "desert.shape.smoothness", 10.5, debugMode);
        ATD::randOffset     = TOML::vec2(file, "desert.shape.rotationOffset", {0.3, 1.8}, debugMode);
        ATD::randomizedSize = TOML::vec2(file, "desert.shape.sizeOffset", {1, 1.3}, debugMode);

        LOG::LOG_DUMPER("Done Reading Desert Config", LOG::LogType::INFO);
    }

    // mountains
    {
        namespace ATM = AT::MOUNTAIN;

        LOG::LOG_DUMPER("Started Reading Mountain Config", LOG::LogType::INFO);

        // mountain.general
        ATM::amountOfMountains  = TOML::int32(file, "mountain.general.amount", 2, debugMode);
        ATM::sizeOfMountains    = TOML::int32(file, "mountain.general.size", 40, debugMode);

        // mountain.shape
        ATM::perlinScale    = TOML::float32(file, "mountain.shape.perlinScale", 0.055, debugMode);
        ATM::smoothness     = TOML::float32(file, "mountain.shape.smoothness", 10.5, debugMode);
        ATM::randOffset     = TOML::vec2(file, "mountain.shape.rotationOffset", {0.2, 1.8}, debugMode);
        ATM::randomizedSize = TOML::vec2(file, "mountain.shape.sizeOffset", {0.8, 1.5}, debugMode);

        // mountain.low
        ATM::shorelineWidth         = TOML::int32(file, "mountain.low.width", 6, debugMode);
        ATM::shallowWaterMultiplier = TOML::vec2(file, "mountain.low.multiplier", {1, 1.2}, debugMode);

        // mountain.high
        ATM::shallowWaterWidth      = TOML::int32(file, "mountain.high.width", 15, debugMode);
        ATM::shallowWaterMultiplier = TOML::vec2(file, "mountain.high.multiplier", {0.8, 1.2}, debugMode);

        LOG::LOG_DUMPER("Done Reading Mountain Config", LOG::LogType::INFO);
    }

    LOG::INFO("Done reading map config");

    return 0;
}