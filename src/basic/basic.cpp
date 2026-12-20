#include "basic.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>



// 左是否是右的子路径
bool isBase(fs::path path_, fs::path base_){
    path_ = path_.lexically_normal();
    base_ = base_.lexically_normal();
    auto baseIt = base_.begin();
    auto pathIt = path_.begin();
    for(;baseIt != base_.end() && pathIt != path_.end();
        ++baseIt, ++pathIt){
        if(*baseIt != *pathIt)return false;
    }
    if(baseIt == base_.end() && pathIt != path_.end())return true;
    return false;
}


//递归向上查找项目根目录
fs::path getProjRootPath(){ 
    fs::path currentPath = fs::current_path();
    while(currentPath != currentPath.root_path()){
        auto config = currentPath / CONFIG_FILE_NAME;
        if(fs::exists(config) && fs::is_regular_file(config)){
            return currentPath;
        }
        currentPath = currentPath.parent_path();
    }
    return "";
}

//获取项目配置
ini::Config getCcbConfig(void){
    fs::path currentPath = fs::current_path();
    fs::path projRootPath = getProjRootPath();
    std::ifstream fin;
    fin.open(projRootPath / CONFIG_FILE_NAME);
    if(fin.is_open() == false)throw std::runtime_error("ccb：打开项目配置失败");
    std::string configString;
    std::string configLine;
    while(std::getline(fin, configLine)){
        configString += configLine + "\n";
    }
    fin.close();
    return ini::Config::fromString(configString);
}

//获取ccb全局配置
ini::Config getGlobalConfig(void){
    fs::path home = std::getenv("HOME");
    fs::path globalConfigPath = home / GLOBAL_CONFIG_FILE_PATH;
    
    if(fs::exists(globalConfigPath.parent_path()) == false){
        fs::create_directories(globalConfigPath.parent_path());
    }
    if(fs::is_directory(globalConfigPath.parent_path()) == false){
        throw std::runtime_error("ccb：" + globalConfigPath.parent_path().string() + " 不是目录");
    }
    if(fs::exists(globalConfigPath) == false){
        std::ofstream fout;
        fout.open(globalConfigPath);
        if(fout.is_open() == false){
            throw std::runtime_error("ccb：创建全局配置失败");
        }
        //创建初始全局配置
        fout << "[global]\n";
        fout << "clang = /usr/bin/clang\n";
        fout << "clang++ = /usr/bin/clang++\n";
        fout << "appLanguage = Chinese\n";

        fout.close();
    }
    if(fs::exists(globalConfigPath) && fs::is_directory(globalConfigPath)){
        throw std::runtime_error("ccb：" + globalConfigPath.string() + "是目录");
    }

    std::ifstream fin;
    fin.open(globalConfigPath);
    if(fin.is_open() == false)throw std::runtime_error("ccb：打开全局配置失败");

    std::string configString;
    std::string configLine;

    while(std::getline(fin, configLine)){
        configString += configLine + "\n";
    }
    fin.close();
    return ini::Config::fromString(configString);
    
}

int runExe(const std::string& exe_, std::vector<std::string> argv_){
    pid_t pid = fork();
    if(pid == -1){//fork失败
        return -1;
    }
    //子进程
    if(pid == 0){
        std::vector<char*> argv;
        for(auto& s: argv_){
            argv.push_back(s.data());
        }
        argv.push_back(nullptr);
        execvp(exe_.data(), argv.data());
        _exit(-1);
        return -1;
    }
    int clangSta;
    waitpid(pid, &clangSta, 0);
    if(WIFEXITED(clangSta)){
        return WEXITSTATUS(clangSta);
    }
    return -1;
}



//检查环境
bool checkGlobalEnv(void){
    //检查全局配置
    try{
        ini::Config globalConfig = getGlobalConfig();
        fs::path clangppPath = globalConfig["global"]["clang++"];
        fs::path clangPath = globalConfig["global"]["clang"];

        if(fs::exists(clangPath) == false){
            std::cout << "全局配置错误：clang不存在\n";
            return false;
        }
        if(fs::exists(clangppPath) == false){
            std::cout << "全局配置错误：clang++不存在\n";
            return false;
        }
    }
    catch(const ini::IniParseError& e){
        std::cout << "全局配置ini解析错误：" << e.what() << "\n";
        return false;
    }


    return true;
}

bool checkProjEnv(void){
    //检查项目配置
    try{
        fs::path projRootPath = getProjRootPath();
        if(projRootPath == ""){
            std::cout << "当前不在项目目录中\n";
            return false;
        }
        ini::Config config = getCcbConfig();
        if(isStringInList(config["project"]["language"], {"c", "cpp"}) == false){
            std::cout << "项目配置错误：language不是cpp或c\n";
            return false;
        }
    }catch(const ini::IniParseError& e){
        std::cout << "项目配置ini解析错误：" << e.what() << "\n";
        return false;
    }

    return true;

}

//字符串是否在列表中
bool isStringInList(const std::string& str_, const std::vector<std::string>& list_){
    for(const std::string& s : list_){
        if(str_ == s)return true;
    }
    return false;
}

// 写入配置
bool writeProjConfig(const ini::Config& config_){
    std::ofstream fout;
    fout.open(getProjRootPath() / CONFIG_FILE_NAME);
    if(fout.is_open() == false){
        return false;
    }
    fout << config_.toString() << "\n";
    return true;

}

// 相对于项目根目录的相对路径
fs::path absolutePath(fs::path path_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    if(path_.has_parent_path() == false){
        return projRootPath / path_;
    }
    path_ = fs::relative(path_, fs::relative(currentPath, projRootPath));
    path_ = fs::absolute(path_).lexically_normal();

    return path_;
}

//compile_commands.json
js::JsonNode makeBuildPlan(void){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    js::JsonNode compxx_json{"[]"};
    //拼包含路径
    std::vector<std::string> includePaths;
    for(auto& p : config["includePath"].data()){
        if(p.second != "enable")continue;
        fs::path includePath = fs::relative(absolutePath(p.first), projRootPath);
        includePaths.emplace_back(includePath.string());
    }

    for(const auto& p :config["src"].data()){
        if(p.second != "enable")continue;
        if(p.first.empty())continue;
        js::JsonNode obj{"{}"};
        obj.asObject()["directory"] = js::JsonNode::fromValue(projRootPath.string());
        obj.asObject()["file"] = js::JsonNode::fromValue(projRootPath/ p.first);
        auto& argu =  obj.asObject()["arguments"] = js::JsonNode{"[]"};
        auto& arguArr = argu.asArray();
        arguArr.emplace_back(js::JsonNode::fromValue(globalConfig["global"]["clang++"]));
        arguArr.emplace_back(js::JsonNode::fromValue("-std="+config["project"]["cpp_std"]));
        for(const auto& s : includePaths){
            arguArr.emplace_back(js::JsonNode::fromValue("-I" + absolutePath(s).string()));
        }
        arguArr.emplace_back(js::JsonNode::fromValue("-c"));
        arguArr.emplace_back(js::JsonNode::fromValue(absolutePath(p.first)));
        compxx_json.asArray().emplace_back(obj);
    }
    return compxx_json;
}


