#pragma once

#include "Components.h"
#include <string>
#include <cstddef>
#include <memory>

class Entity
{
private:
    friend class EntityManager;

    std::size_t id;
    std::string tag;
    bool alive = true;

    Entity(const std::size_t i, const std::string& t);
public:
    std::shared_ptr<CTransform> cTransform;
    std::shared_ptr<CShape> cShape;
    std::shared_ptr<CCollision> cCollision;
    std::shared_ptr<CInput> cInput;
    std::shared_ptr<CScore> cScore;
    std::shared_ptr<CLifeSpan> cLifeSpan;
    
    std::size_t get_id() const;
    const std::string& get_tag() const;
    bool isAlive() const;
    void destroy();
};