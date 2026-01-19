#include "GameSprite.h"

GameSprite::GameSprite()
{
	pTexture = NULL;
	Width = 0;
	Height = 0;
}

GameSprite::~GameSprite()
{
	if (pTexture)
		pTexture->Release(); //tồn tại dữ liệu ảnh thì phải giải phóng
}

HRESULT GameSprite::Load(ID3D10Device* pDevice, int ResourceID)
{
	//tìm xem có tồn tại ID resource không
	HRSRC hResInfo = FindResource(GetModuleHandle(NULL), MAKEINTRESOURCE(ResourceID), L"PNG");
	if (!hResInfo)
	{
		DebugOut((wchar_t*)L"[ERROR] FindResource failed! Check the ", ResourceID, " or type 'PNG'\n");
		return E_FAIL;
	}

	//tồn tại thì nạp vào RAM
	HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
	if (!hResData)
	{
		DebugOut((wchar_t*)L"[ERROR] LoadResource failed!\n");
		return E_FAIL;
	}

	//nạp xong rồi khóa con trỏ chỉ tới dữ liệu đó trong RAM
	void* pData = LockResource(hResData);
	DWORD Size = SizeofResource(GetModuleHandle(NULL), hResInfo);

	//Nạp dữ liệu thô đó vào Card màn hình (tạo Texture)
	D3DX10_IMAGE_LOAD_INFO LoadInfo;
	ZeroMemory(&LoadInfo, sizeof(LoadInfo));
	LoadInfo.BindFlags = D3D10_BIND_SHADER_RESOURCE;
	LoadInfo.Format = DXGI_FORMAT_FROM_FILE;

	//Tạo Texture từ vùng nhớ đó (FromMemory)
	// Hàm này xịn hơn FromResource vì nó nhận dữ liệu thô, không quan tâm Resource Type là gì
	HRESULT hr = D3DX10CreateShaderResourceViewFromMemory(
		pDevice,
		pData,
		Size,
		&LoadInfo,
		NULL,
		&pTexture,
		NULL
	);

	if (FAILED(hr))
	{
		DebugOut((wchar_t*)L"[ERROR] Failed to create texture from memory\n");
		return E_FAIL;
	}

	//---cấu hình mặc định cho sprite---//
	ID3D10Resource* pRes = NULL;
	pTexture->GetResource(&pRes);

	D3D10_TEXTURE2D_DESC desc;
	((ID3D10Texture2D*)pRes)->GetDesc(&desc);

	Width = (float)desc.Width;
	Height = (float)desc.Height;

	pRes->Release();

	// Setup sprite cơ bản
	SpriteInfo.pTexture = pTexture;
	SpriteInfo.TexCoord.x = 0.0f; // Cắt từ góc 0
	SpriteInfo.TexCoord.y = 0.0f;
	SpriteInfo.TexSize.x = 1.0f;  // Lấy hết ảnh
	SpriteInfo.TexSize.y = 1.0f;
	SpriteInfo.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f); // Giữ nguyên màu

	return hr;
}

void GameSprite::Draw(ID3DX10Sprite* SpriteObject, float x, float y)
{
	if (SpriteObject && pTexture)
	{
		//Tạo ma trận dịch chuyển đến vị trí x, y
		D3DXMATRIX matProjection;

		//DirectX 10 vẽ từ tâm hoặc góc tùy setup, nhưng công thức này sẽ đưa ảnh đến đúng tọa độ x,y pixel
		D3DXMatrixTranslation(&matProjection, x, y, 0.1f);

		//Áp dụng ma trận vào sprite
		SpriteInfo.matWorld = matProjection;

		//Vẽ ngay lập tức
		SpriteObject->DrawSpritesImmediate(&SpriteInfo, 1, 0, 0);
	}
}