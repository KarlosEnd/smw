#include "sprite_registry.h"
#include <unordered_map>

namespace {
    std::unordered_map<uint8, SpriteRegistry::EntityFactory> g_factories;
}

void SpriteRegistry::Register(uint8 sprite_id, EntityFactory factory) {
    g_factories[sprite_id] = std::move(factory);
}

void SpriteRegistry::Unregister(uint8 sprite_id) {
    g_factories.erase(sprite_id);
}

void SpriteRegistry::Clear() {
    g_factories.clear();
}

Entity* SpriteRegistry::Create(uint8 sprite_id, uint8 slot) {
    auto it = g_factories.find(sprite_id);
    if (it == g_factories.end() || !it->second)
        return nullptr;
    return it->second(sprite_id, slot);
}
