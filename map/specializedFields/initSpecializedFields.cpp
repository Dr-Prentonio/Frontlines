//
// Created by tobias on 24.10.26.
//

#include "../../header/dev/debugLogging.hpp"
#include "../../header/misc/generalClasses.hpp"
#include "../../header/map/terrainClasses.hpp"
#include "../../header/map/advTerrain.hpp"
#include "../../header/toolbox/textureRelated.hpp"

void TERRAIN::FOLIAGE::GENERAL::init() {
    std::string oakAdr {}, spruceAdr {}, cottonAdr {}, oilAdr {}, stoneAdr {};

    // trees
    oakAdr = "assets/Fields/oakTreeIcon.png";
    spruceAdr = "assets/Fields/spruceTreeIcon.png";
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.oak, oakAdr) != 0)         LOG::WARN("Err in oakTreeIcon");
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.spruce, spruceAdr) != 0)   LOG::WARN("Err in spruceTreeIcon");

    // cotton
    cottonAdr = "assets/Fields/cottonFieldIcon.png";
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.cotton, cottonAdr) != 0)   LOG::WARN("Err in cottonFieldIcon");

    // oil
    oilAdr = "assets/Fields/oilFieldIcon.png";
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.oil, oilAdr) != 0)         LOG::WARN("Err in oilFieldIcon");

    // stone
    stoneAdr = "assets/Fields/stoneFieldIcon.png";
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.stone, stoneAdr) != 0)       LOG::WARN("Err in stoneFieldIcon");

    // init the whole vector (it now uses world cords)
    worldTileUsage.assign(ADV_TERRAIN::mapSize.x * ADV_TERRAIN::mapSize.y, false);

    LOG::INIT_SUCCESS("Created Textures successfully");
}