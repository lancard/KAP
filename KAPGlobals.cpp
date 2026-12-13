#include "KAPGlobals.h"
#include <winhttp.h>

#pragma comment(lib, "winhttp.lib")

std::unordered_map<std::string, EuroScopePlugIn::CPosition> gFirBoundaryFixMap;
std::unordered_map<std::string, EuroScopePlugIn::CPosition> gFixMap;
std::unordered_map<std::string, EuroScopePlugIn::CPosition> gAirportMap;
std::unordered_map<std::string, EuroScopePlugIn::CPosition> gRunwayMap;

std::unordered_map<std::string, std::vector<int>> gCallsignFrequencyMap;
std::mutex gCallsignFrequencyMapMutex;

int ConvertHzToKHz(int hz)
{
	return (hz + 500) / 1000;
}

std::string FormatKHzAsString(int khz)
{
	char buf[32];
	snprintf(buf, sizeof(buf), "%d.%03d", khz / 1000, khz % 1000);
	return buf;
}

std::string GetHttpText(const std::string &url)
{
	try
	{
		int wlen = MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, nullptr, 0);
		std::wstring wurl(wlen, 0);
		MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, &wurl[0], wlen);

		URL_COMPONENTS comp = {0};
		comp.dwStructSize = sizeof(comp);

		wchar_t host[256] = {};
		wchar_t path[2048] = {};
		comp.lpszHostName = host;
		comp.dwHostNameLength = 256;
		comp.lpszUrlPath = path;
		comp.dwUrlPathLength = 2048;

		if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &comp))
			return "";

		HINTERNET hSession = WinHttpOpen(
			L"HttpClient/1.0",
			WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
			WINHTTP_NO_PROXY_NAME,
			WINHTTP_NO_PROXY_BYPASS,
			0);
		if (!hSession)
			return "";

		WinHttpSetTimeouts(hSession, 5000, 5000, 5000, 5000);

		HINTERNET hConnect = WinHttpConnect(hSession, comp.lpszHostName, comp.nPort, 0);
		if (!hConnect)
		{
			WinHttpCloseHandle(hSession);
			return "";
		}

		HINTERNET hRequest = WinHttpOpenRequest(
			hConnect,
			L"GET",
			comp.lpszUrlPath,
			nullptr,
			WINHTTP_NO_REFERER,
			WINHTTP_DEFAULT_ACCEPT_TYPES,
			comp.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
		if (!hRequest)
		{
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			return "";
		}

		if (!WinHttpSendRequest(
				hRequest,
				WINHTTP_NO_ADDITIONAL_HEADERS,
				0,
				WINHTTP_NO_REQUEST_DATA,
				0,
				0,
				0) ||
			!WinHttpReceiveResponse(hRequest, nullptr))
		{
			WinHttpCloseHandle(hRequest);
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			return "";
		}

		std::string response;
		DWORD sizeAvailable = 0;
		do
		{
			if (!WinHttpQueryDataAvailable(hRequest, &sizeAvailable) || sizeAvailable == 0)
				break;

			std::string buffer(sizeAvailable, '\0');
			DWORD bytesRead = 0;
			if (!WinHttpReadData(hRequest, &buffer[0], sizeAvailable, &bytesRead))
				break;

			response.append(buffer.data(), bytesRead);
		} while (sizeAvailable > 0);

		WinHttpCloseHandle(hRequest);
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		return response;
	}
	catch (...)
	{
		return "";
	}
}

std::string ToUpper(std::string value)
{
	std::transform(value.begin(), value.end(), value.begin(),
				   [](unsigned char c)
				   { return static_cast<char>(std::toupper(c)); });
	return value;
}

std::string Trim(const std::string &value)
{
	size_t start = 0;
	while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start])))
		++start;

	if (start == value.size())
		return "";

	size_t end = value.size() - 1;
	while (end > start && std::isspace(static_cast<unsigned char>(value[end])))
		--end;

	return value.substr(start, end - start + 1);
}

EuroScopePlugIn::CPosition ParsePositionFromStrings(
	const std::string &latitude,
	const std::string &longitude)
{
	EuroScopePlugIn::CPosition position;
	position.LoadFromStrings(longitude.c_str(), latitude.c_str());
	return position;
}

std::vector<std::string> SplitString(const std::string &value, const std::string &delimiter)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t position = 0;
	while ((position = value.find(delimiter, start)) != std::string::npos)
	{
		result.push_back(value.substr(start, position - start));
		start = position + delimiter.size();
	}
	result.push_back(value.substr(start));
	return result;
}

COLORREF ConvertHsvToColorRef(double h, double s, double v)
{
	double c = v * s;
	double x = c * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0));
	double m = v - c;

	double r = 0.0;
	double g = 0.0;
	double b = 0.0;

	if (h < 60)
	{
		r = c;
		g = x;
	}
	else if (h < 120)
	{
		r = x;
		g = c;
	}
	else if (h < 180)
	{
		g = c;
		b = x;
	}
	else if (h < 240)
	{
		g = x;
		b = c;
	}
	else if (h < 300)
	{
		r = x;
		b = c;
	}
	else
	{
		r = c;
		b = x;
	}

	return RGB(
		static_cast<BYTE>((r + m) * 255),
		static_cast<BYTE>((g + m) * 255),
		static_cast<BYTE>((b + m) * 255));
}

COLORREF GetDestinationAirportColor(const char *airport)
{
	std::uint32_t hash = 2166136261u;

	while (*airport)
	{
		hash ^= static_cast<std::uint8_t>(*airport++);
		hash *= 16777619u;
	}

	return ConvertHsvToColorRef(std::fmod(hash * 137.508, 360.0), 0.85, 0.85);
}
