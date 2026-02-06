#pragma once

#include "UIImageDX9.h"
#include <d3dx9.h>
#include <utility>

struct stImageStructure
{
	IDirect3DTexture9* hTexHandler;
	char szFilename[256];
	int width;
	int height;
	int iFileFormat;
};

namespace UI
{
	class ImageLoaderDX9
	{
	public:
		ImageLoaderDX9();
		virtual ~ImageLoaderDX9();


		static void SetScale(class ImageDX9* pImage, int iW, int iH, D3DXVECTOR2* pVector);
		static class ImageDX9* Swap(ImageDX9* ptr);
		static class ImageDX9* LoadImage(const char* pszFile, ...);
		static std::pair<class ImageDX9*, class ImageDX9*> LoadActiveImage(char* pszFile1, char* pszFile2);

		static void DeleteImage(ImageDX9* ptr);


	};

	BOOL DecryptBMP(char* pBuffer, unsigned int uBufferSize);
	BOOL DecryptTGA(char* pBuffer, unsigned int uBufferSize);
}