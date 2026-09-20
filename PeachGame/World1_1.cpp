#include "pch.h"
#include "World1_1.h"

CWorld1_1::CWorld1_1(int id, LPCWSTR filePath) : CLevelScene(id, filePath)
{
	//load .json map file
	this->mapFilePath = "Resources\\Map\\Level_0.json";
	this->texBaseId = 2000;
}