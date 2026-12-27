#pragma once

#include <vector>
#include "Entity.h"

class EntityManager
{
private:
    std::vector<std::shared_ptr<Entity>> entities;
    std::size_t total_entities = 0;
public:
    std::shared_ptr<Entity> addEntity(const std::string& tag);
    const std::vector<std::shared_ptr<Entity>>& getEntities() const;
};