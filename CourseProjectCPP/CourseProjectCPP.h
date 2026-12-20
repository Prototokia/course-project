// CourseProjectCPP.h : включаемый файл для стандартных системных включаемых файлов
// или включаемые файлы для конкретного проекта.

#pragma once

#include "cards/basecard.hpp"
#include "cards/cardpile.hpp"
#include "cards/barriercard.hpp"
#include "cards/fireballcard.hpp"
#include "cards/magicintuitioncard.hpp"
#include "cards/manaraycard.hpp"
#include "cards/cardfactory.hpp"

#include "entities/player.hpp"
#include "entities/enemy.hpp"
#include "entities/enemies/enemyfactory.hpp"

#include "events/ieventoption.hpp"
#include "events/randomevent.hpp"
#include "events/eventaction.hpp"
#include "events/eventfactory.hpp"
#include "events/witchdealevent.hpp"
#include "events/altarofforgettingevent.hpp"
#include "events/brokenanvilevent.hpp"
#include "events/treasurechestevent.hpp"

#include "combat/combatcontroller.hpp"
#include "combat/damagedealer.hpp"
#include "combat/itarget.hpp"
#include "combat/ieffectreceiver.hpp"
#include "combat/baseeffect.hpp"
#include "combat/battlereward.hpp"

#include "combat/iintent.hpp"
#include "combat/intents/attackintent.hpp"
#include "combat/intents/blockintent.hpp"
#include "combat/intents/healintent.hpp"
#include "combat/intents/applyeffectintent.hpp"
#include "combat/intents/compositeintent.hpp"

#include "combat/effects/weaknesseffect.hpp"
#include "combat/effects/vulnerableeffect.hpp"
#include "combat/effects/strengtheffect.hpp"

#include <iostream>
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include <cstddef>


// TODO: установите здесь ссылки на дополнительные заголовки, требующиеся для программы.