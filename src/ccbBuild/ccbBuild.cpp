#include "ccbBuild.h"
#include "basic.h"

#include <iostream>
#include <filesystem>

namespace fs = std::filesystem ;

//ccb build
void ccbBuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    //debug构建
    if(arg_.hasOption("d")||arg_.hasOption("debug")){
        if(arg_.hasOption("r") || arg_.hasOption("release")){
            std::cout << "请使用一个构建选项\n";
            return;
        }
        //拼编译命令
        std::vector<std::string> argv;
        argv.emplace_back("clang++");
        for(auto& p : config["src"].data()){
            if(p.second != "enable")continue;
            fs::path srcFile = projRootPath / "src/" / p.first;
            argv.emplace_back(srcFile.string());
        }
        argv.emplace_back("-o");
        argv.emplace_back(config["project"]["target"]);
        fs::path targetPath = config["project"]["target"];
        if(targetPath.has_parent_path() 
        && (fs::exists(targetPath.parent_path()) == false
          ||(fs::exists(targetPath.parent_path()) && fs::is_directory(targetPath.parent_path()) == false
        ))){
            fs::create_directories(projRootPath / targetPath.parent_path());
        }
        runExe("/usr/bin/clang++", argv);
        return;
    }
    //release构建
    if(arg_.hasOption("r")||arg_.hasOption("release")){
        return;
    }
    std::cout << "用法：\n";
    std::cout << "  ccb build --release/-r/--debug/-d\n";
    std::cout << "  在build目录中进行构建，并在设定目录中生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";
    return;
}
