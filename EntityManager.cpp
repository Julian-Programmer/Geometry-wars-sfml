#include "EntityManager.h"

std::shared_ptr<Entity> EntityManager::addEntity(const std::string& tag)
{
    auto e = std::shared_ptr<Entity>(new Entity(total_entities, tag));
    total_entities += 1;
    entities.push_back(e);
    return e;
}

const std::vector<std::shared_ptr<Entity>>& EntityManager::getEntities() const
{
    return entities;
}