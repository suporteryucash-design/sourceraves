
#include "UIImageLoaderDX9.h"
#include "UIImageDX9.h"
#include "NewEngine/DirectX/DXGraphicEngine.h"
#include "Utils/_common.h"
#include "Utils/Macros.h"
#include <memory>

typedef std::shared_ptr<stImageStructure> pImageSt_ptr;

std::vector<UI::ImageDX9*> vImageResource;

namespace UI
{
	BOOL DecryptBMP(char* pBuffer, unsigned int uBufferSize)
	{
		if (uBufferSize < 14)
			return FALSE;

		if ((pBuffer[0] != 'B') || (pBuffer[1] != 'M'))
		{
			pBuffer[0] = 'B';
			pBuffer[1] = 'M';

			for (unsigned char c = 2; c < 14; c++)
				pBuffer[c] -= (c * c);
		}

		pBuffer[2] = 0;
		pBuffer[3] = 0;
		pBuffer[4] = 0;
		pBuffer[5] = 0;

		return TRUE;
	}

	BOOL DecryptTGA(char* pBuffer, unsigned int uBufferSize)
	{
		if (uBufferSize < 18)
			return FALSE;

		if ((pBuffer[0] == 'G') && (pBuffer[1] == '8'))
		{
			pBuffer[0] = 0;
			pBuffer[1] = 0;

			for (unsigned char c = 2; c < 18; c++)
				pBuffer[c] -= (c * c);
		}

		return TRUE;
	}



	ImageLoaderDX9::ImageLoaderDX9()
	{
	}

	ImageLoaderDX9::~ImageLoaderDX9()
	{
	}

	void ImageLoaderDX9::SetScale(UI::ImageDX9* pImage, int iW, int iH, D3DXVECTOR2* pVector)
	{
		if (pImage->GetWidth() > iW)
			pVector->x = (float)pImage->GetWidth() / (float)iW;
		else
			pVector->x = (float)iW / (float)pImage->GetWidth();

		if (pImage->GetHeight() > iH)
			pVector->y = (float)pImage->GetHeight() / (float)iH;
		else
			pVector->y = (float)iH / (float)pImage->GetHeight();
	}

	class ImageDX9* ImageLoaderDX9::Swap(ImageDX9* ptr)
	{
		for (UINT u = 0; u < vImageResource.size(); u++)
		{
			if (vImageResource[u]->GetPointer() == ptr)
			{
				char szFileName[256];
				STRINGCOPY(szFileName, vImageResource[u]->GetFileName());
				vImageResource[u]->SetFile("t");
				delete vImageResource[u];
				vImageResource[u] = LoadImage(szFileName);
				return vImageResource[u];
				break;
			}
		}
		return NULL;
	}

	UI::ImageDX9* ImageLoaderDX9::LoadImage(const char* pszFile, ...)
	{
		char szBuf[1024];
		ZeroMemory(szBuf, 1024);
		va_list ap;
		va_start(ap, pszFile);
		_vsnprintf_s(szBuf, 1024, 1023, pszFile, ap);
		va_end(ap);

		// Get the size of string
		int iStrNameSize = lstrlenA(szBuf);
		if (iStrNameSize <= 4)
		{
			return NULL;
		}

		for (UINT u = 0; u < vImageResource.size(); u++)
		{
			if (STRINGCOMPARE(vImageResource[u]->GetFileName(), szBuf))
			{
				vImageResource[u]->AddRef();
				return vImageResource[u];
			}
		}

		D3DXIMAGE_INFO SrcInfo;

		// Define temp Alloc
		UI::ImageDX9* pImage = new UI::ImageDX9();

		// Use a magenta colourkey
		D3DCOLOR colorkey = 0xFFFF00FF;

		// Open File Memory
		FILE* fp;
		fopen_s(&fp, szBuf, "rb");
		if (fp)
		{
			// Get File Size
			UINT uFileSize;
			fseek(fp, 0, SEEK_END);
			uFileSize = ftell(fp);
			fseek(fp, 0, SEEK_SET);

			// Buffer Read
			char* pBuffer = new char[uFileSize];

			// Read Buffer
			fread(pBuffer, uFileSize, 1, fp);
			fclose(fp);

			// Check Decrypt
			std::string strFileExtension = GetFileExtension_(szBuf);
			if (strFileExtension.compare("bmp") == 0)
			{
				if (!DecryptBMP(pBuffer, uFileSize))
				{
					delete pBuffer;
					return NULL;
				}
			}
			if (strFileExtension.compare("tga") == 0)
			{
				if (!DecryptTGA(pBuffer, uFileSize))
				{
					delete pBuffer;
					return NULL;
				}
			}


			// Get Image Info
			D3DXGetImageInfoFromFileInMemory(pBuffer, uFileSize, &SrcInfo);

			if (SrcInfo.ImageFileFormat == D3DXIFF_BMP)
				colorkey = 0xFF000000;

			IDirect3DTexture9* hTexture;


			// Load image from file.
			if (FAILED(D3DXCreateTextureFromFileInMemoryEx(GRAPHICENGINE->GetDevice(), pBuffer, uFileSize, SrcInfo.Width, SrcInfo.Height, 1, 0, (D3DFORMAT)D3DX_FROM_FILE, D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, SrcInfo.ImageFileFormat == D3DXIFF_BMP ? D3DCOLOR_ARGB(255, 0, 0, 0) : 0, &SrcInfo, NULL, &hTexture)))
			{
				if (FILEEXIST(szBuf) == false)
				{
					char szTextureError[512] = { 0 };
					STRINGFORMAT(szTextureError, "Could not find file %s\n", szBuf);
					MessageBoxA(0, szTextureError, "Error", MB_ICONERROR | MB_OK);
					ExitProcess(0);
				}
			}
			pImage->SetWidth(SrcInfo.Width);
			pImage->SetHeight(SrcInfo.Height);
			pImage->SetFormat(SrcInfo.ImageFileFormat);
			pImage->SetFile(szBuf);
			pImage->SetID(vImageResource.size(), hTexture);

			vImageResource.push_back(pImage);

			delete pBuffer;

			pImage->AddRef();

			return pImage;
		}

		return NULL;
	}

	std::pair<UI::ImageDX9*, UI::ImageDX9*> ImageLoaderDX9::LoadActiveImage(char* pszFile1, char* pszFile2)
	{
		UI::ImageDX9* f = ImageLoaderDX9::LoadImage(pszFile1);
		UI::ImageDX9* s = ImageLoaderDX9::LoadImage(pszFile2);
		return std::pair<UI::ImageDX9*, UI::ImageDX9*>(f, s);
	}

	void ImageLoaderDX9::DeleteImage(ImageDX9* ptr)
	{
		if (ptr)
		{
			ptr->DecRef();

			if (ptr->GetRef() == 0)
			{
				for (std::vector<UI::ImageDX9*>::iterator it = vImageResource.begin(); it != vImageResource.end(); it++)
				{
					UI::ImageDX9* pc = (*it);

					if (pc == ptr)
					{
						LPDIRECT3DTEXTURE9 lp = pc->GetTexture();
						RELEASE(lp);
						DELET(pc);

						it = vImageResource.erase(it);
						break;
					}
				}
			}
		}
	}


}