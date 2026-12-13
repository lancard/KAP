#include "CKRWPlugin.h"
#include "CKRWScreen.h"

CKRWPlugin::CKRWPlugin()
	: EuroScopePlugIn::CPlugIn(EuroScopePlugIn::COMPATIBILITY_CODE,
		MY_PLUGIN_NAME.c_str(),
		MY_PLUGIN_VERSION.c_str(),
		MY_PLUGIN_DEVELOPER.c_str(),
		MY_PLUGIN_COPYRIGHT.c_str())
{
	// get curl download command --------------------
	WCHAR buf[MAX_PATH];
	buf[0] = 0;

	HMODULE hm;
	if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, L"EuroScopePlugInInit", &hm))
	{
		GetModuleFileNameW(hm, buf, sizeof(buf) / sizeof(WCHAR));
		PathRemoveFileSpecW(buf);
	}

	wstring dllpath(buf);
	dllpath.append(L"\\curl.exe");

	GetTempPathW(MAX_PATH - 2, buf);
	tempImagePath.append(buf);
	tempImagePath.append(L"\\weather_image.png");

	wstring downloadCommand;
	downloadCommand.append(dllpath);
	downloadCommand.append(L" --silent -q -k \"https://www.weather.go.kr/w/cgi-bin/rdr_new/nph-vs_rdr_cmp_img?cmp=SFC&obs=HSR&qcd=PTY&acc=&aws=1&map=HR&color=C4&legend=1&size=640&zoom_level=0&zoom_x=0000000&zoom_y=0000000&ZRa=200&ZRb=1.6&rand=12160&gis=&rnexdisp=0&griddisp=0&disp=X\" --output ");
	downloadCommand.append(tempImagePath);

	for (char x : downloadCommand)
		curlDownloadCommand += x;
	// get curl download command --------------------


	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	DisplayUserMessage("Message", "KRW", std::string("Version " + MY_PLUGIN_VERSION + " loaded").c_str(), false, false, false, false, false);

	DownloadImage();
	Sleep(1000);
	ReloadImage();
}


CKRWPlugin::~CKRWPlugin()
{
	DeleteObject(hImage);
	GdiplusShutdown(gdiplusToken);
}

void CKRWPlugin::OnTimer(int counter)
{
	if (counter % (3 * 60) == 0) {
		DownloadImage();
	}

	// 10초 후 갱신
	if (counter % (3 * 60) == 10) {
		ReloadImage();
		/*
		void (*functionPointer)(const char* allmsg, const char* msg, int f);
		functionPointer = (void (*)(const char*, const char*, int))0xEB1F30;
		const char* metar = "$ARserver:RKRR_A_CTR:METAR:RKSI 120930Z 14006KT 1000 NSC 04/M01 Q1099 NOSIG\r\n";
		functionPointer(metar, metar+3, 2);
		DisplayUserMessage("Message", "KRW", std::string("METAR UPDATE").c_str(), false, false, false, false, false);
		*/
	}
}

void CKRWPlugin::DownloadImage(void)
{
	WinExec(curlDownloadCommand.c_str(), SW_HIDE);

	DisplayUserMessage("Message", "KRW", std::string("Image downloading...").c_str(), false, false, false, false, false);
}

void CKRWPlugin::ReloadImage(void)
{
	if (hImage != NULL) {
		HBITMAP old = hImage;
		hImage = NULL;
		DeleteObject(old);
	}

	Gdiplus::Bitmap* bitmap = new Gdiplus::Bitmap(tempImagePath.c_str(), false);
	bitmap->GetHBITMAP(NULL, &hImage);
	delete bitmap;

	if (hImage == NULL) {
		DisplayUserMessage("Message", "KRW", std::string("Image load failed.").c_str(), false, false, false, false, false);
	}
	else {
		DisplayUserMessage("Message", "KRW", std::string("Image reloaded").c_str(), false, false, false, false, false);
	}
}

void CKRWPlugin::OnNewMetarReceived(const char* sStation, const char* sFullMetar)
{
//	DisplayUserMessage("Message", "KRW", sFullMetar, false, false, false, false, false);
};


CRadarScreen * CKRWPlugin::OnRadarScreenCreated(const char * sDisplayName,
	bool NeedRadarContent,
	bool GeoReferenced,
	bool CanBeSaved,
	bool CanBeCreated)
{
	DisplayUserMessage("Message", "KRW", (std::string("Radio Direction Finder plugin activated on ") + sDisplayName).c_str(), false, false, false, false, false);
	
	return new CKRWScreen(this);
}
