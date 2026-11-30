#include "stdafx.h"
#include "WindowsSettingHelper.h"
#include "TrafficMonitor.h"

bool CWindowsSettingHelper::m_light_theme{};
bool CWindowsSettingHelper::IsWindows10LightTheme()
{
    return m_light_theme;
}

void CWindowsSettingHelper::CheckWindows10LightTheme()
{
    if (theApp.m_win_version.IsWindows10OrLater())
    {
        HKEY hKey;
        DWORD dwThemeData(0);
        LONG lRes = RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0, KEY_READ, &hKey);
        if (lRes == ERROR_SUCCESS) {
            GetDWORDRegKeyData(hKey, L"SystemUsesLightTheme", dwThemeData);
            m_light_theme = (dwThemeData != 0);
        }
        else
        {
            m_light_theme = false;
        }
        RegCloseKey(hKey);
    }
    else
    {
        m_light_theme = false;
    }
}

bool CWindowsSettingHelper::IsDotNetFramework4Point5Installed()
{
    DWORD netFramewordRelease{};
    if (!GetDWORDRegKeyData(HKEY_LOCAL_MACHINE, L"Software\\Microsoft\\NET Framework Setup\\NDP\\v4\\Full", L"Release", netFramewordRelease))
        return false;
    return netFramewordRelease >= 379893;
}

bool CWindowsSettingHelper::IsDotNetFramework4Point7Point2Installed()
{
    DWORD netFrameworkRelease{};
    if (!GetDWORDRegKeyData(HKEY_LOCAL_MACHINE, L"Software\\Microsoft\\NET Framework Setup\\NDP\\v4\\Full", L"Release", netFrameworkRelease))
        return false;
    return netFrameworkRelease >= 461808;
}

bool CWindowsSettingHelper::GetPawnIOVersion(wstring& version_str)
{
    version_str.clear();
    const wchar_t* sub_key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\PawnIO";
    const REGSAM access_modes[] = { KEY_READ, KEY_READ | KEY_WOW64_64KEY };
    for (REGSAM sam : access_modes)
    {
        HKEY hKey = NULL;
        if (::RegOpenKeyExW(HKEY_LOCAL_MACHINE, sub_key, 0, sam, &hKey) == ERROR_SUCCESS)
        {
            DWORD type = 0;
            DWORD cbData = 0;
            LONG ret = ::RegQueryValueExW(hKey, L"DisplayVersion", NULL, &type, NULL, &cbData);
            if (ret == ERROR_SUCCESS && (type == REG_SZ || type == REG_EXPAND_SZ) && cbData > 0)
            {
                std::vector<wchar_t> buf(cbData / sizeof(wchar_t) + 1, L'\0');
                if (::RegQueryValueExW(hKey, L"DisplayVersion", NULL, &type, reinterpret_cast<LPBYTE>(buf.data()), &cbData) == ERROR_SUCCESS)
                {
                    version_str = buf.data();
                    ::RegCloseKey(hKey);
                    return !version_str.empty();
                }
            }
            ::RegCloseKey(hKey);
        }
    }
    return false;
}

bool CWindowsSettingHelper::IsPawnIOInstalled(int min_major, int min_minor)
{
    wstring version_str;
    if (!GetPawnIOVersion(version_str))
        return false;
    int major = 0;
    int minor = 0;
    int parsed = swscanf_s(version_str.c_str(), L"%d.%d", &major, &minor);
    if (parsed == 1)
        return (major > min_major) || (major == min_major && min_minor == 0);
    if (parsed >= 2)
        return (major > min_major) || (major == min_major && minor >= min_minor);
    return false;
}

bool CWindowsSettingHelper::IsTaskbarShowingInAllDisplays()
{
    DWORD data{};
    if (!GetDWORDRegKeyData(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"MMTaskbarEnabled", data))
        return true;
    return data != 0;
}

bool CWindowsSettingHelper::IsTaskbarWidgetsBtnShown()
{
    if (!theApp.m_taskbar_data.is_windows_web_experience_detected)
        return false;
    DWORD data{};
    if (!GetDWORDRegKeyData(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"TaskbarDa", data))
        return true;
    return data != 0;
}

bool CWindowsSettingHelper::IsTaskbarCenterAlign()
{
    DWORD data{};
    if (!GetDWORDRegKeyData(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"TaskbarAl", data))
        return true;
    return data != 0;
}

LONG CWindowsSettingHelper::GetDWORDRegKeyData(HKEY hKey, const wstring& strValueName, DWORD& dwValueData)
{
    DWORD dwBufferSize(sizeof(DWORD));
    DWORD dwResult(0);
    LONG lError = ::RegQueryValueExW(hKey, strValueName.c_str(), NULL, NULL, reinterpret_cast<LPBYTE>(&dwResult), &dwBufferSize);
    if (lError == ERROR_SUCCESS)
        dwValueData = dwResult;
    return lError;
}

bool CWindowsSettingHelper::GetDWORDRegKeyData(HKEY keyParent, const wstring& strKeyName, const wstring& strValueName, DWORD& dwValueData)
{
    CRegKey key;
    if (key.Open(keyParent, strKeyName.c_str(), KEY_READ) != ERROR_SUCCESS)
        return false;
    return (key.QueryDWORDValue(strValueName.c_str(), dwValueData) == ERROR_SUCCESS);
}
