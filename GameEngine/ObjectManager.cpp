#include "pch.h"
#include "ObjectManager.h"
#include "Collision.h"
#include "Game.h"
#include "Debug.h"
#include <cmath>

//safe margins outside the camera view
#define ACTIVE_ZONE_PADDING 64.0f
#define DESTROY_ZONE_PADDING 128.0f

void CObjectManager::InitGrid(int mapWidth, int mapHeight)
{
	if (grid != NULL) delete grid;
	grid = new CGrid(mapWidth, mapHeight);
}

void CObjectManager::AddObject(std::unique_ptr<CGameObject> obj)
{
	if (obj->IsStatic() && grid != NULL)
	{
		grid->Insert(obj.get());
	}
	//add everything to the main list to manage RAM
	objects.push_back(std::move(obj));
}

void CObjectManager::Update(DWORD dt, CCamera* cam, CMap* gameMap)
{
	float screenWidth = cam->GetViewWidth();	//visible part of the world, in world pixels
	float screenHeight = cam->GetViewHeight();
	float cx = cam->GetCamX();
	float cy = cam->GetCamY();

	//active zone (đi tới đâu active tới đó vro)
	float active_left = cx - ACTIVE_ZONE_PADDING;
	float active_right = cx + screenWidth + ACTIVE_ZONE_PADDING;
	float active_top = cy - ACTIVE_ZONE_PADDING;
	float active_bottom = cy + screenHeight + ACTIVE_ZONE_PADDING;

	//destroy zone - if an activated object leaves this, it gets deleted
	float destroy_left = cx - DESTROY_ZONE_PADDING;
	float destroy_right = cx + screenWidth + DESTROY_ZONE_PADDING;
	float destroy_top = cy - DESTROY_ZONE_PADDING;
	float destroy_bottom = (gameMap != NULL) ? (float)gameMap->GetMapHeight() + DESTROY_ZONE_PADDING : cy + screenHeight + DESTROY_ZONE_PADDING;

	std::vector<LPGAMEOBJECT> dynamicActiveObjects;

	//FIND ACTIVE OBJECTS & CLEAN UP FAR OBJECTS
	for (size_t i = 0; i < objects.size(); i++)
	{
		LPGAMEOBJECT obj = objects[i].get();

		//skip collision detect with static object
		if (obj->IsDeleted() || obj->IsStatic()) 
			continue;

		//keep player active
		if (obj == player)
		{
			dynamicActiveObjects.push_back(obj);
			continue;
		}

		float l, t, r, b;
		obj->GetBoundingBox(l, t, r, b);

		if (r >= active_left && l <= active_right && b >= active_top && t <= active_bottom)
		{
			if (!obj->IsActivated()) obj->SetActivated(true);
			dynamicActiveObjects.push_back(obj);
		}
		else
		{
			if (obj->IsActivated())
			{
				if (r < destroy_left || l > destroy_right || t > destroy_bottom || b < destroy_top)
				{
					DebugOut(L"[DESPAWN] Dynamic Entity out of bounds -> Marked for deletion.\n");
					obj->Delete();
				}
			}
		}
	}

	//CALCULATE COLLISIONS & MOVEMENT
	for (size_t i = 0; i < dynamicActiveObjects.size(); i++)
	{
		LPGAMEOBJECT dynObj = dynamicActiveObjects[i];
		float l, t, r, b;
		dynObj->GetBoundingBox(l, t, r, b);

		//small list of nearby objects for collision checking
		std::vector<LPGAMEOBJECT> coObjectsForThisFrame;

		//get nearby static objects (bricks/ground) from the Grid
		if (grid != NULL)
		{	
			float vx, vy;
				dynObj->GetSpeed(vx, vy); //displacement from current velocity, not a cached member that can go stale
				grid->GetObjectsInSweptArea(l, t, r, b, vx * dt, vy * dt, coObjectsForThisFrame);
		}

		//add other moving objects (monsters/player) to the list
		for (size_t j = 0; j < dynamicActiveObjects.size(); j++)
		{
			if (i != j) coObjectsForThisFrame.push_back(dynamicActiveObjects[j]);
		}

		//update position and check collisions with the nearby list
		dynObj->Update(dt, &coObjectsForThisFrame);
	}

	if (grid != NULL) grid->PurgeDeletedObjects();

	objects.erase(
		std::remove_if(objects.begin(), objects.end(),
			[](const std::unique_ptr<CGameObject>& obj) {
				return obj->IsDeleted();
			}),
		objects.end()
	);
}

void CObjectManager::Render(CCamera* cam)
{
	//draw static objects
	if (grid != NULL)
	{
		std::vector<LPGAMEOBJECT> renderObjects;
		grid->GetObjectsInCamera(cam->GetCamX(), cam->GetCamY(), (int)std::ceil(cam->GetViewWidth()), (int)std::ceil(cam->GetViewHeight()), renderObjects);

		for (LPGAMEOBJECT obj : renderObjects)
		{
			obj->Render(cam);
		}
	}

	//draw dynamic objects
	for (size_t i = 0; i < objects.size(); i++)
	{
		if (!objects[i]->IsDeleted())
		{
			if (!objects[i]->IsStatic())
			{
				objects[i]->Render(cam);
			}
			//draw UI on top of everything
			objects[i]->RenderUI();
		}
	}
}

void CObjectManager::Clear()
{
	if (grid != NULL) grid->Clear();
	objects.clear();
	player = NULL;
}