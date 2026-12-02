#include "pch.h"
#include "EntityFactory.h"
#include "Debug.h"

void CEntityFactory::Register(const std::string& id, Creator creator)
{
	creators[id] = std::move(creator);
}

std::unique_ptr<CGameObject> CEntityFactory::Create(const EntityConfig& cfg) const
{
	auto it = creators.find(cfg.id);
	if (it == creators.end())
	{
		DebugOut(L"[WARNING] Map entity '%hs' has no registered creator, skipped.\n", cfg.id.c_str());
		return NULL;
	}
	return it->second(cfg);
}
