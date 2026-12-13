#pragma once

#include <string>
#include "KAPChecker.h"

class CKAPRadarScreen;

class CKAPWeatherRadar
{
public:
	static constexpr const char *ImageUrl =
		"https://www.weather.go.kr/w/cgi-bin/rdr_new/nph-vs_rdr_cmp_img"
		"?cmp=SFC&obs=HSR&qcd=PTY&acc=&aws=1&map=HR&color=C4&legend=1"
		"&size=640&zoom_level=0&zoom_x=0000000&zoom_y=0000000"
		"&ZRa=200&ZRb=1.6&gis=&rnexdisp=0&griddisp=0&disp=X";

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
