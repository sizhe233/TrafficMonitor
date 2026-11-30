#pragma once
class CWindowsSettingHelper
{
public:
    static bool IsWindows10LightTheme();				//判断Windows是否为浅色主题
    static void CheckWindows10LightTheme();
    static bool IsDotNetFramework4Point5Installed();	//判断是否安装了.Net Framework 4.5 (https://docs.microsoft.com/zh-cn/dotnet/framework/migration-guide/how-to-determine-which-versions-are-installed)
    static bool IsDotNetFramework4Point7Point2Installed(); //判断是否安装了.Net Framework 4.7.2
    static bool GetPawnIOVersion(wstring& version_str); //获取已安装的PawnIO驱动版本号
    static bool IsPawnIOInstalled(int min_major = 2, int min_minor = 0); //判断是否已安装满足最低版本要求的PawnIO驱动
    static bool IsTaskbarShowingInAllDisplays();        //是否在所有显示器上显示了任务栏

    //Windows11相关设置
    static bool IsTaskbarWidgetsBtnShown();             //任务栏是否显示了“小组件”按钮
    static bool IsTaskbarCenterAlign();                  //任务栏是否居中

private:
    static LONG GetDWORDRegKeyData(HKEY hKey, const wstring& strValueName, DWORD& dwValueData);
    static bool GetDWORDRegKeyData(HKEY keyParent, const wstring& strKeyName, const wstring& strValueName, DWORD& dwValueData);

private:
    static 	bool m_light_theme;
};

