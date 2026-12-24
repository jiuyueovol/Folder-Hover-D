#pragma once
#include <map>
#include <string>
static std::map<std::wstring,std::wstring> cfg={{L"delay",L"200"},
{L"showOnDesktop",L"true"},
{L"showInExplorer",L"true"},
{L"extensions",L"show"},
{L"hideNativeTooltip",L"true"},
{L"language",L"zh"},
{L"folderSizeLimit",L"10"},
{L"dateStyle",L"short"},
{L"chart",L"true"},
{L"fields.type",L"false"},
{L"fields.size",L"true"},
{L"fields.exactBytes",L"false"},
{L"fields.created",L"false"},
{L"fields.modified",L"true"},
{L"fields.accessed",L"false"},
{L"fields.attributes",L"false"},
{L"fields.dimensions",L"true"},
{L"fields.duration",L"true"},
{L"fields.version",L"true"},
{L"fields.target",L"true"},
{L"fields.folderSize",L"true"},
{L"fields.contents",L"true"},
{L"fields.folderPreview",L"false"},
{L"fields.location",L"false"},
{L"appearance.theme",L"custom"},
{L"appearance.background",L"solid"},
{L"appearance.opacity",L"100"},
{L"appearance.accentColor",L"#BF8D61"},
{L"appearance.accentBar",L"false"},
{L"appearance.shadow",L"true"},
{L"appearance.animation",L"true"},
{L"appearance.cornerRadius",L"15"},
{L"appearance.fontFamily",L"Segoe UI Variable Text"},
{L"appearance.fontSize",L"13"},
{L"appearance.maxWidth",L"380"},
{L"appearance.icon",L"true"},
{L"appearance.thumbnail",L"true"},
{L"appearance.iconSize",L"32"},
{L"appearance.customBackground",L"#FFFCF6"},
{L"appearance.customText",L"#332C23"},
{L"appearance.customLabel",L"#786E60"}};
int Wh_GetIntSetting(PCWSTR key){auto& v=cfg[key];return v==L"true"?1:_wtoi(v.c_str());}
PCWSTR Wh_GetStringSetting(PCWSTR key){return cfg[key].c_str();}
namespace WindhawkUtils{
struct StringSetting{PCWSTR s; StringSetting(PCWSTR p):s(p){} PCWSTR get(){return s;}};
template<class T> void SetFunctionHook(T,T,T*){}
}
#define Wh_Log(...) ((void)0)
