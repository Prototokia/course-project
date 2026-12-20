# CMakeList.txt: проект CMake для CourseProjectCPP; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
cmake_minimum_required (VERSION 3.10)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("CourseProjectCPP")

# Добавьте источник в исполняемый файл этого проекта.
add_executable (CourseProjectCPP 
    "CourseProjectCPP.cpp" 
    "CourseProjectCPP.h"

    "ui/combatview.hpp"
    "ui/combatview.cpp"
    "ui/consoleinput.hpp"
    "ui/consoleinput.cpp"
    "ui/mainmenu.hpp"
    "ui/mainmenu.cpp"
    "ui/dungeonview.hpp"
    "ui/dungeonview.cpp"
    "gamesession.cpp"
    "gamesession.hpp"
    
    #Cards
    "cards/basecard.cpp"
    "cards/basecard.hpp"
    "cards/cardpile.cpp"
    "cards/cardpile.hpp"
    "cards/cardfactory.cpp"
    "cards/cardfactory.hpp"
    "cards/barriercard.cpp"
    "cards/barriercard.hpp"
    "cards/fireballcard.cpp"
    "cards/fireballcard.hpp"
    "cards/magicintuitioncard.cpp"
    "cards/magicintuitioncard.hpp"
    "cards/manaraycard.cpp"
    "cards/manaraycard.hpp"
    "cards/manasparkcard.cpp"
    "cards/manasparkcard.hpp"
    "cards/clonecard.cpp"
    "cards/clonecard.hpp"
    "cards/cometcard.cpp"
    "cards/cometcard.hpp"
    "cards/icespearcard.hpp"
    "cards/icespearcard.cpp"
    "cards/skillfulbarriercard.hpp"
    "cards/skillfulbarriercard.cpp"
    "cards/firestormcard.hpp"
    "cards/firestormcard.cpp"
    "cards/fractalcard.hpp"
    "cards/fractalcard.cpp"
    "cards/healingcard.hpp"
    "cards/healingcard.cpp"
    "cards/doomstarscard.hpp"
    "cards/doomstarscard.cpp"
    "cards/soulsiphonecard.hpp"
    "cards/soulsiphonecard.cpp"

    #Entities
    "entities/player.cpp"
    "entities/player.hpp"
    "entities/enemy.hpp"
    "entities/enemy.cpp"

    #Enemies
    "entities/enemies/enemyfactory.hpp"
    "entities/enemies/enemyfactory.cpp"
    "entities/enemies/slime.hpp"
    "entities/enemies/slime.cpp"
    "entities/enemies/skeleton.hpp"
    "entities/enemies/skeleton.cpp"
    "entities/enemies/witch.hpp"
    "entities/enemies/witch.cpp"
    "entities/enemies/ghost.hpp"
    "entities/enemies/ghost.cpp"
    "entities/enemies/animatedarmor.hpp"
    "entities/enemies/animatedarmor.cpp"
    "entities/enemies/finalboss.hpp"
    "entities/enemies/finalboss.cpp"

    #Events
    "events/eventaction.hpp"
    "events/ieventoption.hpp"
    "events/randomevent.hpp"
    "events/randomevent.cpp"
    "events/eventfactory.hpp"
    "events/eventfactory.cpp"
    "events/options/eventoptions.hpp"
    "events/options/eventoptions.cpp"
    "events/witchdealevent.hpp"
    "events/witchdealevent.cpp"
    "events/altarofforgettingevent.hpp"
    "events/altarofforgettingevent.cpp"
    "events/brokenanvilevent.hpp"
    "events/brokenanvilevent.cpp"
    "events/treasurechestevent.hpp"
    "events/treasurechestevent.cpp"

    #Combat
    "combat/combatcontroller.hpp"
    "combat/combatcontroller.cpp"
    "combat/damagedealer.hpp"
    "combat/damagedealer.cpp"
    "combat/itarget.hpp"
    "combat/ieffectreceiver.hpp"
    "combat/baseeffect.hpp"
    "combat/baseeffect.cpp"
    "combat/battlereward.hpp"
    "combat/battlereward.cpp"

    #Intents
    "combat/iintent.hpp"
    "combat/intents/attackintent.hpp"
    "combat/intents/attackintent.cpp"
    "combat/intents/blockintent.hpp"
    "combat/intents/blockintent.cpp"
    "combat/intents/healintent.hpp"
    "combat/intents/healintent.cpp"
    "combat/intents/applyeffectintent.hpp"
    "combat/intents/applyeffectintent.cpp"
    "combat/intents/compositeintent.hpp"
    "combat/intents/compositeintent.cpp"

    #Effects
    "combat/effects/weaknesseffect.hpp"
    "combat/effects/weaknesseffect.cpp"
    "combat/effects/vulnerableeffect.hpp"
    "combat/effects/vulnerableeffect.cpp"
    "combat/effects/strengtheffect.hpp"
    "combat/effects/strengtheffect.cpp"
    "combat/effects/stuneffect.hpp"
    "combat/effects/stuneffect.cpp"
    "combat/effects/cloneeffect.cpp"
    "combat/effects/cloneeffect.hpp"
    "combat/effects/drawcardperturneffect.cpp"
    "combat/effects/drawcardperturneffect.hpp"
    "combat/effects/soulsiphoneeffect.cpp"
    "combat/effects/soulsiphoneeffect.hpp"

    "policies/ihealingpolicy.hpp"
    "policies/standardhealingpolicy.cpp"
    "policies/standardhealingpolicy.hpp"
    "policies/enhancedhealingpolicy.cpp"
    "policies/enhancedhealingpolicy.hpp"

    #Dungeon rooms
    "dungeon/dungeonmap.hpp"
    "dungeon/dungeonmap.cpp"
    "dungeon/rooms/baseroom.hpp"
    "dungeon/rooms/baseroom.cpp"

    #Shop
    "dungeon/rooms/shop/offer.hpp"
    "dungeon/rooms/shop/offer.cpp"
    "dungeon/rooms/shop/shopcatalog.hpp"
    "dungeon/rooms/shop/shopcatalog.cpp"
    "dungeon/rooms/shop/shoproom.hpp"
    "dungeon/rooms/shop/shoproom.cpp"

    "dungeon/rooms/restroom.hpp"
    "dungeon/rooms/restroom.cpp"
    "dungeon/rooms/combatroom.hpp"
    "dungeon/rooms/combatroom.cpp"
    "dungeon/rooms/eventroom.hpp"
    "dungeon/rooms/eventroom.cpp"

    "exceptions/gameruleexceptions.hpp"

    "utils/percent.hpp"
    "utils/readinteger.hpp"
    "utils/consolecolor.hpp"
)

target_include_directories(CourseProjectCPP PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(CourseProjectCPP PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
