#include "ccbBuild.h"
#include "basic.h"

#include <iostream>
#include <filesystem>



//ccb build
int ccbBuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();

    // 构建
    if(arg_.hasOption("d") || arg_.hasOption("debug") 
    || arg_.hasOption("r") || arg_.hasOption("release")){

        //生成target目录
        fs::path targetPath = config["project"]["target"];
        if(targetPath.has_parent_path() 
        && (fs::exists(targetPath.parent_path()) == false
          ||(fs::exists(targetPath.parent_path()) && fs::is_directory(targetPath.parent_path()) == false))
        ){
            fs::create_directories(projRootPath / targetPath.parent_path());
        }
        auto clangArgv = makeClangArgv();
        clangArgv.emplace_back("-o");
        clangArgv.emplace_back(absolutePath(config["project"]["target"]));

        //debug
        if(arg_.hasOption("d") || arg_.hasOption("debug")){
            if(arg_.hasOption("r") || arg_.hasOption("release")){
                std::cout << "构建失败：只能输入一个编译选项\n";
                return -1;
            }

            clangArgv.emplace_back("-g");
            clangArgv.emplace_back("-O0");
        }
        //release
        else{
            clangArgv.emplace_back("-DNDEBUG");
            clangArgv.emplace_back("-O2");
        }

        for(auto s : clangArgv){
            std::cout << s << " ";
        }
        std::cout << "\n\n";
        int buildReturn  = runExe(globalConfig["global"]["clang++"], clangArgv);
        if(buildReturn != 0){
            std::cout << "ccb：clang构建失败\n";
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
