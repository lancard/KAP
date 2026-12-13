#pragma once

#include <string>
#include "KAPChecker.h"

class CKAPRadarScreen;

class CKAPWeatherRadar
{
public:
	static constexpr const char *ImageUrl = "https://www.vatkor.net/images/weather.png";

	CKAPWeatherRadar(CKAPRadarScreen *screen);
	~CKAPWeatherRadar();

	bool SetImageData(const std::string &imageData);
	void Draw(HDC hDC);

private:
	CKAPRadarScreen *m_screen;
	ULONG_PTR m_gdiplusToken = 0;
	HBITMAP m_image = nullptr;
	int m_imageWidth = 0;
	int m_imageHeight = 0;
	EuroScopePlugIn::CPosition m_topLeft;
	EuroScopePlugIn::CPosition m_bottomRight;
};
