#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include "GameObject.h"
#include "Map.h"

//
// Turns the entities listed in the map (EntityConfig, identified by the LDtk entity name) into game objects.
// The engine only owns the lookup; the game registers what each name builds:
//
//   factory.Register("Goomba", [](const EntityConfig& c) { return std::make_unique<CGoomba>(c.x, c.y); });
//
// Adding a new enemy/block/item is then one Register call, not another branch in the scene's Load.
//
class CEntityFactory
{
public:
	typedef std::function<std::unique_ptr<CGameObject>(const EntityConfig&)> Creator;

private:
	std::unordered_map<std::string, Creator> creators;

public:
	void Register(const std::string& id, Creator creator);

	//returns NULL (and logs a warning) when nothing is registered under cfg.id
	std::unique_ptr<CGameObject> Create(const EntityConfig& cfg) const;
};
