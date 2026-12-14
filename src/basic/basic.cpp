#include "basic.h"
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>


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
    if(fin.is_open() == false)throw std::runtime_error("ccb：不在项目目录中");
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
    wait(NULL);
    return 0;
}





