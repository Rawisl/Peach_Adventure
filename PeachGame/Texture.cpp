#include "Texture.h"
#include "Debug.h"
CTexture::CTexture()
{
	_tex = NULL;
	_rsview = NULL;
	_width = -1;
	_height = -1;
}

CTexture::CTexture(ID3D10Texture2D* tex, ID3D10ShaderResourceView* rsview)
{
	this->_tex = tex;
	this->_rsview = rsview;

	D3D10_TEXTURE2D_DESC desc;
	this->_tex->GetDesc(&desc);
	this->_width = desc.Width;
	this->_height = desc.Height;
}

HRESULT CTexture::LoadFromResource(ID3D10Device* pDevice, int ResourceID)
{
	//không làm hàm load theo cách trong sách vì cách load resource từ đường dẫn bên ngoài vào khác với load resource được nhúng thẳng vào trong project

	//tìm xem có tồn tại ID resource không
	HRSRC hResInfo = FindResource(GetModuleHandle(NULL), MAKEINTRESOURCE(ResourceID), L"PNG");
	if (!hResInfo)
	{
		DebugOut((wchar_t*)L"[ERROR] FindResource failed! Check the ", ResourceID, " or type 'PNG'\n", _W(__FILE__), __LINE__);
		return E_FAIL;
	}

	//tồn tại thì nạp vào RAM
	HGLOBAL hResData = LoadResource(GetModuleHandle(NULL), hResInfo);
	if (!hResData)
	{
		DebugOut((wchar_t*)L"[ERROR] LoadResource failed!\n", _W(__FILE__), __LINE__);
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

	//Tạo Texture từ vùng nhớ đó (FromMemory), dùng hàm này để không quan tâm Resource Type là gì
	//Lưu trực tiếp vào biến _rsview của class
	HRESULT hr = D3DX10CreateShaderResourceViewFromMemory(
		pDevice,
		pData,
		Size,
		&LoadInfo,
		NULL,
		&_rsview,
		NULL
	);

	if (FAILED(hr))
	{
		DebugOut((wchar_t*)L"[ERROR] Failed to create texture from memory\n", _W(__FILE__), __LINE__);
		return E_FAIL;
	}

	//Lấy texture2D từ VIEW
	ID3D10Resource* pRes = NULL;
	_rsview->GetResource(&pRes); // Hàm này tự tăng biến đếm sử dụng của pRes lên 1

	// Ép kiểu về Texture2D và lưu vào biến thành viên
	_tex = (ID3D10Texture2D*)pRes;   //pRes gắn thẳng vào _tex, cuối cùng khi giải phóng _tex thì sẽ giảm pRes về 0, nếu ko lưu vào _tex thì phải gọi release pRex ngay ở dưới sau khi lấy xong width, height

	//get infor from a texture
	D3D10_TEXTURE2D_DESC desc;
	((ID3D10Texture2D*)pRes)->GetDesc(&desc);

	_width = (float)desc.Width;
	_height = (float)desc.Height;


	return S_OK;

}
