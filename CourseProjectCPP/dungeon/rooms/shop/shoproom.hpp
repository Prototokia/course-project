#pragma once

#include "dungeon/rooms/baseroom.hpp"
#include "dungeon/rooms/shop/shopcatalog.hpp"

namespace dungeon
{

class ShopRoom final : public BaseRoom
{
private:
    ShopCatalog m_catalog;

public:
    void Interact(entities::Player& player) override;
};

}
