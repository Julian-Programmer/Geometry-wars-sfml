#include "Entity.h"

Entity::Entity(std::size_t i, const std::string& t)
{
    id = i;
    tag = t;
}

std::size_t Entity::get_id() const
{
    return id;
}

const std::string& Entity::get_tag() const
{
    return tag;
}

bool Entity::isAlive() const
{
    return alive;
}

void Entity::destroy()
{
    alive = false;
}