#pragma once

#include <vector>
#include <map>
#include "Entity.h"

typedef std::vector<std::shared_ptr<Entity>> EntityVec;


class EntityManager
{
private:
    EntityVec entities;
    EntityVec toAdd;
    std::map<std::string, EntityVec> entityMap;
    std::size_t total_entities = 0;
public:
    std::shared_ptr<Entity> addEntity(const std::string& tag);
    const EntityVec& getEntities() const;
    const EntityVec& getEntities(const std::string& tag);
    void update();
};