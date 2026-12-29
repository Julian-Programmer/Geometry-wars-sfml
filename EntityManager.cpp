#include "EntityManager.h"

std::shared_ptr<Entity> EntityManager::addEntity(const std::string& tag)
{
    auto e = std::shared_ptr<Entity>(new Entity(total_entities, tag));
    total_entities += 1;
    // entities.push_back(e);
    // entityMap[tag].push_back(e);
    toAdd.push_back(e);
    return e;
}

const EntityVec& EntityManager::getEntities() const
{
    return entities;
}

const EntityVec& EntityManager::getEntities(const std::string& tag)
{
    return entityMap[tag];
}

void EntityManager::update()
{
    for (auto& en : toAdd)
    {
        entities.push_back(en);
        entityMap[en->get_tag()].push_back(en);
    }
    toAdd.clear();
    
    EntityVec entities_alive;
    for (auto& e : entities)
    {
        if (e->isAlive() == 1)
        {
            entities_alive.push_back(e);
        }
    }
    entities = entities_alive;

    for (auto& pair : entityMap)
    {
        EntityVec entities_alive_map;
        for (auto& s : pair.second)
        {
            if (s->isAlive() == 1)
            {
                entities_alive_map.push_back(s);
            }
        }
        pair.second = entities_alive_map;
    }
}