//
// Created by Tobias on 14.12.26.
//

#include "../header/dev/debugLogging.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/map/advTerrain.hpp"
#include "../header/toolbox/tomlHelpers.hpp"

int MAIN::CORE::INIT::readTerrainConfig() {

    // alias's
    namespace TOML = TOOLBOX::TOML::READ;
    namespace AT = ADV_TERRAIN;

    constexpr bool debugMode = true;

    toml::table file {};
    if (TOOLBOX::TOML::GENERAL::openFile("./config/terrain.toml", file) != 0) {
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

int MAIN::CORE::INIT::readBuildingConfig() {

    namespace TOML = TOOLBOX::TOML::READ;

    toml::table file {};
    if (TOOLBOX::TOML::GENERAL::openFile("./config/buildings.toml", file) != 0) {
        return -1;
    }

    // reading out the factory costs
    {
        namespace FAC = BUILDING::FACTORY;

        LOG::LOG_DUMPER("started reading factory costs", LOG::LogType::INFO);

        // wood facs
        FAC::costs.woodFac.wood  = TOML::int32(file, "factory.wood.cost.wood");
        FAC::costs.woodFac.stone = TOML::int32(file, "factory.wood.cost.stone");
        FAC::costs.woodFac.steel = TOML::int32(file, "factory.wood.cost.steel");
        FAC::costs.woodFac.money = TOML::int32(file, "factory.wood.cost.money");

        // stone fac
        FAC::costs.stoneFac.wood  = TOML::int32(file, "factory.stone.cost.wood");
        FAC::costs.stoneFac.stone = TOML::int32(file, "factory.stone.cost.stone");
        FAC::costs.stoneFac.steel = TOML::int32(file, "factory.stone.cost.steel");
        FAC::costs.stoneFac.money = TOML::int32(file, "factory.stone.cost.money");

        // steel fac
        FAC::costs.steelFac.wood  = TOML::int32(file, "factory.steel.cost.wood");
        FAC::costs.steelFac.stone = TOML::int32(file, "factory.steel.cost.stone");
        FAC::costs.steelFac.steel = TOML::int32(file, "factory.steel.cost.steel");
        FAC::costs.steelFac.money = TOML::int32(file, "factory.steel.cost.money");

        // clothing facs
        FAC::costs.clothingFac.wood  = TOML::int32(file, "factory.clothing.cost.wood");
        FAC::costs.clothingFac.stone = TOML::int32(file, "factory.clothing.cost.stone");
        FAC::costs.clothingFac.steel = TOML::int32(file, "factory.clothing.cost.steel");
        FAC::costs.clothingFac.money = TOML::int32(file, "factory.clothing.cost.money");

        // oil fac
        FAC::costs.oilFac.wood  = TOML::int32(file, "factory.oil.cost.wood");
        FAC::costs.oilFac.stone = TOML::int32(file, "factory.oil.cost.stone");
        FAC::costs.oilFac.steel = TOML::int32(file, "factory.oil.cost.steel");
        FAC::costs.oilFac.money = TOML::int32(file, "factory.oil.cost.money");

        // weapon fac
        FAC::costs.weaponFac.wood  = TOML::int32(file, "factory.weapon.cost.wood");
        FAC::costs.weaponFac.stone = TOML::int32(file, "factory.weapon.cost.stone");
        FAC::costs.weaponFac.steel = TOML::int32(file, "factory.weapon.cost.steel");
        FAC::costs.weaponFac.money = TOML::int32(file, "factory.weapon.cost.money");

        LOG::LOG_DUMPER("done reading factory costs", LOG::LogType::INFO);
    }

    // reading out the city costs
    {
        namespace CITY = BUILDING::CITY;

        LOG::LOG_DUMPER("started reading city cost configs", LOG::LogType::INFO);

        CITY::cost.wood  = TOML::int32(file, "city.normal.cost.wood");
        CITY::cost.stone = TOML::int32(file, "city.normal.cost.stone");
        CITY::cost.steel = TOML::int32(file, "city.normal.cost.steel");
        CITY::cost.money = TOML::int32(file, "city.normal.cost.money");

        LOG::LOG_DUMPER("done reading city cost configs", LOG::LogType::INFO);
    }

    // reading out military camp costs
    {
        namespace CAMP = BUILDING::MILITARYCAMP;

        LOG::LOG_DUMPER("started reading military camp costs", LOG::LogType::INFO);

        CAMP::cost.wood  = TOML::int32(file, "military.camp.cost.wood");
        CAMP::cost.stone = TOML::int32(file, "military.camp.cost.stone");
        CAMP::cost.steel = TOML::int32(file, "military.camp.cost.steel");
        CAMP::cost.money = TOML::int32(file, "military.camp.cost.money");

        LOG::LOG_DUMPER("done reading military camp costs", LOG::LogType::INFO);
    }

    {
        namespace DOCKS = BUILDING::DOCKS;

        LOG::LOG_DUMPER("started reading docks configs", LOG::LogType::INFO);

        DOCKS::cost.wood = TOML::int32(file, "docks.cost.wood");
        DOCKS::cost.stone = TOML::int32(file, "docks.cost.stone");
        DOCKS::cost.steel = TOML::int32(file, "docks.cost.steel");
        DOCKS::cost.money = TOML::int32(file, "docks.cost.money");

        LOG::LOG_DUMPER("done reading docks configs", LOG::LogType::INFO);
    }

    LOG::INFO("Done reading building costs configs");

    return 0;
}
