#ifndef BASIC_BASIC_H
#define BASIC_BASIC_H

#include <string>
#include <filesystem>
#include <vector>

#include "ini.h"
#include "json.h"

namespace fs = std::filesystem;

//版本号
inline constexpr std::string VERSION = "0.0.2"; 
//配置文件名
inline constexpr std::string CONFIG_FILE_NAME = "ccb.config";
//全局配置位置 相对于家目录
inline const fs::path GLOBAL_CONFIG_FILE_PATH = ".config/ccb/ccb_global.config";
//合法文件类型
inline const std::vector<std::string> CODE_FILE_TYPE = {
    ".c", ".cpp",".h", ".hpp"
};
//配置中src项的可选项
inline const std::vector<std::string> CONFIG_SRC_TYPE = {
    "enable", "disabel"
};
//配置中includePath项的可选项
inline const std::vector<std::string> CONFIG_INCLUDE_PATH_TYPE = {
    "enable", "disabel"
};

// 左是否是右的子路径
bool isBase(fs::path path_, fs::path base_);

//递归向上查找项目根目录
fs::path getProjRootPath();

//获取项目配置
ini::Config getCcbConfig(void);

//获取ccb全局配置
ini::Config getGlobalConfig(void);

//fork + exec
int runExe(const std::string& exe_, std::vector<std::string> argv_);

//检查全局环境
bool checkGlobalEnv(void);

//检查项目环境
bool checkProjEnv(void);

//字符串是否在列表中
bool isStringInList(const std::string& str_, const std::vector<std::string>& list_);

// 写入配置
bool writeProjConfig(const ini::Config& config_);

// 相对于项目根目录的相对路径
fs::path absolutePath(fs::path path_);

//compile_commands.json
js::JsonNode makeBuildPlan(void);

#endif // BASIC_BASIC_H
