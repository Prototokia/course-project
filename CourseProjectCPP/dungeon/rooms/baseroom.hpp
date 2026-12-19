#pragma once
#include "entities/player.hpp"

#include <vector>

namespace dungeon
{

class BaseRoom
{
private:
    bool m_isVisited{ false };
    std::vector<BaseRoom*> m_connectedRooms;

public:
    virtual ~BaseRoom() noexcept = default;

    BaseRoom() = default;

    BaseRoom(const BaseRoom&) = delete;
    BaseRoom& operator=(const BaseRoom&) = delete;

    BaseRoom(BaseRoom&&) = delete;
    BaseRoom& operator=(BaseRoom&&) = delete;

    virtual void Interact(entities::Player& player) = 0;

    void MarkVisited() noexcept
    {
        m_isVisited = true;
    }

    bool IsVisited() const noexcept
    {
        return m_isVisited;
    }

    void ConnectTo(BaseRoom& room);

    const std::vector<BaseRoom*>& GetConnectedRooms() const noexcept
    {
        return m_connectedRooms;
    }
};

}

