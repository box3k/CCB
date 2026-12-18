#include "ccbCheck.h"
#include "basic.h"
#include "ini.h"

#include <vector>
#include <filesystem>
#include <iostream>


int ccbCheck(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    std::vector<fs::path> sourceFiles;  //所有c/cpp文件
    std::vector<fs::path> headerFiles;  //所有头文件
    std::vector<fs::path> unManagedSourceFiles;  //未追踪的c/cpp文件
    std::vector<fs::path> unManagedIncludePaths;  //未追踪的头文件
    std::vector<fs::path> uselessSourceFiles;  //无效的c/cpp文件
    std::vector<fs::path> uselessIncludePaths;  //无效的头文件
    // ccb check --help
    if(arg_.hasOption("help")){
        std::cout << "用法：\n";
        std::cout << "  ccb check --add/--clear\n";
        std::cout << "  检查未追踪的源码文件与构建配置中无效的项\n";
        std::cout << "  --add 选项将未追踪的.c/.cpp文件纳入管理\n";
        std::cout << "  --clear 选项将构建配置中无效的项清除\n";
        return 0;
    }

    // 递归遍历src目录
    auto getSrcFiles = [&](){
        if(fs::exists(projRootPath/ "src") == false || fs::is_directory(projRootPath / "src") == false){
            return;
        }
        for(const auto& entry : fs::recursive_directory_iterator(projRootPath / "src")){
            fs::path filePath = entry.path();
            // 不是合法类型则直接跳过
            if(isStringInList(filePath.extension(), CODE_FILE_TYPE) == false){
                continue;
            }
            //否则进行判断
            std::string file = fs::relative(filePath, projRootPath);   //相对于项目根目录的路径
            std::string ext = filePath.extension(); //文件扩展名

            if(ext == ".c" || ext == ".cpp"){
                sourceFiles.emplace_back(fs::relative(filePath, projRootPath));
            }
            else if(ext == ".h" || ext == ".hpp"){
                headerFiles.emplace_back(fs::relative(filePath, projRootPath));
            }
        }

    };

    // 判断未追踪情况
    auto getUnManagedFiles = [&](){
        for(const auto& p : sourceFiles){
            if(isStringInList(config["src"][p], CONFIG_SRC_TYPE) == false){
                unManagedSourceFiles.emplace_back(p.string());
            }
        }
        for(const auto& p : headerFiles){
            if(isStringInList(config["includePath"][p.parent_path()], CONFIG_INCLUDE_PATH_TYPE) == false){
                unManagedIncludePaths.emplace_back(p.parent_path().string());
            }
        }

    };

    // 无效配置项
    auto getUselessKeys = [&](){
        //判断文件无效配置
        for(const auto& s : config["src"].data()){
            fs::path configSrcFilePath = s.first;
            configSrcFilePath = absolutePath(configSrcFilePath);
            // 不存在或是目录
            if(fs::exists(configSrcFilePath) == false || fs::is_directory(configSrcFilePath)){
                configSrcFilePath = fs::relative(configSrcFilePath, projRootPath);
                uselessSourceFiles.emplace_back(configSrcFilePath);
            }
        }
        for(const auto& s : config["includePath"].data()){
            fs::path includePathInConfig = s.first;
            includePathInConfig = absolutePath(includePathInConfig);
            //不存在或者不是目录
            if(fs::exists(includePathInConfig) == false || fs::is_directory(includePathInConfig) == false){
                includePathInConfig  = fs::relative(includePathInConfig, projRootPath);
                uselessIncludePaths.emplace_back(includePathInConfig);
                continue;
            }
            bool useable = false;
            for(const auto& p : fs::directory_iterator(includePathInConfig)){
                if(isStringInList(p.path().extension(), {".h", ".hpp"})){
                    useable = true;
                    break;
                }
            }
            if(useable == false){
                includePathInConfig  = fs::relative(includePathInConfig, projRootPath);
                uselessIncludePaths.emplace_back(includePathInConfig);
            }
        }

    };
    
    // 打印检查情况
    auto printCheckStatus = [&](){
        if(unManagedSourceFiles.empty() == false){
            std::cout << "[未追踪的.c/.cpp文件]\n";
            for(const auto& s : unManagedSourceFiles){
                std::cout << s.string() << "\n";
            }
            std::cout << "\n";
        }

        if(unManagedIncludePaths.empty() == false){
            std::cout << "[未追踪的头文件]\n";
            for(const auto& s : unManagedIncludePaths){
                std::cout << s.string() << "\n";
            }
            std::cout << "\n";
        }

        if(uselessSourceFiles.empty() == false){
            std::cout << "[无效的.c/.cpp构建配置项]\n";
            for(const auto& p : uselessSourceFiles){
                std::cout << p.string() << "\n";
            }
            std::cout << "\n";
        }
        if(uselessIncludePaths.empty() == false){
            std::cout << "[无效includePath配置]\n";
            for(const auto& p : uselessIncludePaths){
                std::cout << p.string() << "\n";
            }
            std::cout << "\n";
        }
    };
    
    //add
    auto add = [&](){
        for(const auto& p : unManagedSourceFiles){
            config["src"][p] = "enable";
        }
        for(const auto& p : unManagedIncludePaths){
            config["includePath"][p] = "enable";
        }
        if(writeProjConfig(config) == false){
            std::cout << "add 写入项目配置失败\n";
        }
        else{
            std::cout << "已追踪目录内所有源码文件\n";
        }
    };

    //clear
    auto clear = [&](){
        for(const auto& p : uselessSourceFiles){
            config.remove("src", p);
        }
        for(const auto& p : uselessIncludePaths){
            config.remove("includePath", p);
        }
        
        if(writeProjConfig(config) == false){
            std::cout << "clear 写入项目配置失败\n";
        }
        else{
            std::cout << "已清理项目构建配置中所有无效项\n";
        }
    };


    getSrcFiles();
    getUnManagedFiles();
    getUselessKeys();
    printCheckStatus();
    if(arg_.hasOption("add"))add();
    if(arg_.hasOption("clear"))clear();


    return 0;
}

