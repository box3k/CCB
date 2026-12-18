#include "ccbBuild.h"
#include "basic.h"

#include <iostream>
#include <filesystem>


//拼接生成clang编译命令
std::vector<std::string> makeClangArgv(void){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config globalConfig = getGlobalConfig();
    ini::Config config = getCcbConfig();
    //拼编译命令
    std::vector<std::string> argv;
    argv.emplace_back(globalConfig["global"]["clang++"]);    //应用名

    //包含路径
    for(auto& p : config["includePath"].data()){
        if(p.second != "enable")continue;
        fs::path includePath = absolutePath(p.first);
        argv.emplace_back("-I" + includePath.string());
    }

    //编译单元
    for(auto& p : config["src"].data()){
        if(p.second != "enable")continue;
        fs::path srcFile = absolutePath(p.first);
        argv.emplace_back(srcFile.string());
    }

    argv.emplace_back("-o");
    argv.emplace_back(absolutePath(config["project"]["target"]));
    return argv;
}

//ccb build
int ccbBuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();

    // 构建
    if(arg_.hasOption("d")||arg_.hasOption("debug") 
    || arg_.hasOption("r")||arg_.hasOption("release")){

        //生成target目录
        fs::path targetPath = config["project"]["target"];
        if(targetPath.has_parent_path() 
        && (fs::exists(targetPath.parent_path()) == false
          ||(fs::exists(targetPath.parent_path()) && fs::is_directory(targetPath.parent_path()) == false))
        ){
            fs::create_directories(projRootPath / targetPath.parent_path());
        }
        auto clangArgv = makeClangArgv();
        for(auto s : clangArgv){
            std::cout << s << " ";
        }
        std::cout << "\n\n";
        int buildReturn  = runExe(globalConfig["global"]["clang++"], clangArgv);
        if(buildReturn != 0){
            std::cout << "ccb：构建失败\n";
        }
        else std::cout << "构建完成，目标文件 " << config["project"]["target"] << "\n";
        return buildReturn;
    }
    std::cout << "用法：\n";
    std::cout << "  ccb build --release/-r/--debug/-d\n";
    std::cout << "  在build目录中进行构建，并在设定目录中生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";
    std::cout << "  TODO：release/debug区分，以及编译警告等级配置尚未完成\n";
    return -1;
}
