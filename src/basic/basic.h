#ifndef BASIC_BASIC_H
#define BASIC_BASIC_H

#include <string>
#include <filesystem>
#include <vector>

#include "ini.h"

namespace fs = std::filesystem;

inline constexpr std::string VERSION = "0.0.1";
inline constexpr std::string CONFIG_FILE_NAME = "ccb.config";
// 左是否是右的子路径
bool isBase(fs::path path_, fs::path base_);

//递归向上查找项目根目录
fs::path getProjRootPath();

//获取项目配置
ini::Config getCcbConfig(void);

//fork + exec
int runExe(const std::string& exe_, std::vector<std::string> argv_);


#endif // BASIC_BASIC_H
