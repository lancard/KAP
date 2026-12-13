#include "KAPWeatherRadar.h"
#include "KAPRadarScreen.h"
#include <gdiplus.h>
#include <objidl.h>
#include <cstring>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "msimg32.lib")

using namespace Gdiplus;

CKAPWeatherRadar::CKAPWeatherRadar(CKAPRadarScreen *screen)
	: m_screen(screen)
{
	GdiplusStartupInput startupInput;
	GdiplusStartup(&m_gdiplusToken, &startupInput, nullptr);

	m_topLeft.m_Latitude = 40.2180210;
	m_topLeft.m_Longitude = 120.6673708;
	m_bottomRight.m_Latitude = 30.7433705;
	m_bottomRight.m_Longitude = 133.0699039;
}

CKAPWeatherRadar::~CKAPWeatherRadar()
{
	if (m_image)
		DeleteObject(m_image);
	if (m_gdiplusToken)
		GdiplusShutdown(m_gdiplusToken);
}

bool CKAPWeatherRadar::SetImageData(const std::string &imageData)
{
	if (imageData.empty())
		return false;

	HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, imageData.size());
	if (!memory)
		return false;

	void *buffer = GlobalLock(memory);
	if (!buffer)
	{
		GlobalFree(memory);
		return false;
	}

	memcpy(buffer, imageData.data(), imageData.size());
	GlobalUnlock(memory);

	IStream *stream = nullptr;
	if (FAILED(CreateStreamOnHGlobal(memory, TRUE, &stream)))
	{
		GlobalFree(memory);
		return false;
	}

	HBITMAP newImage = nullptr;
	int newWidth = 0;
	int newHeight = 0;
	{
		Bitmap bitmap(stream, FALSE);
		if (bitmap.GetLastStatus() == Ok)
		{
			newWidth = static_cast<int>(bitmap.GetWidth());
			newHeight = static_cast<int>(bitmap.GetHeight());
			bitmap.GetHBITMAP(Color(0, 0, 0, 0), &newImage);
		}
	}
	stream->Release();

	if (!newImage || newWidth <= 0 || newHeight <= 0)
	{
		if (newImage)
			DeleteObject(newImage);
		return false;
	}

	if (m_image)
		DeleteObject(m_image);

	m_image = newImage;
	m_imageWidth = newWidth;
	m_imageHeight = newHeight;
	m_screen->RequestRefresh();
	return true;
}

void CKAPWeatherRadar::Draw(HDC hDC)
{
	if (!m_image)
		return;

	POINT topLeft = m_screen->ConvertCoordFromPositionToPixel(m_topLeft);
	POINT bottomRight = m_screen->ConvertCoordFromPositionToPixel(m_bottomRight);

	HDC memoryDC = CreateCompatibleDC(hDC);
	HBITMAP oldImage = static_cast<HBITMAP>(SelectObject(memoryDC, m_image));

	BLENDFUNCTION blend = {};
	blend.BlendOp = AC_SRC_OVER;
	blend.SourceConstantAlpha = 30;
	blend.AlphaFormat = AC_SRC_ALPHA;

	AlphaBlend(
		hDC,
		topLeft.x,
		topLeft.y,
		bottomRight.x - topLeft.x,
		bottomRight.y - topLeft.y,
		memoryDC,
		0,
		0,
		m_imageWidth,
		m_imageHeight,
		blend);

	SelectObject(memoryDC, oldImage);
	DeleteDC(memoryDC);
}
