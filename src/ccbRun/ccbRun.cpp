#include "ccbRun.h"
#include "basic.h"
#include "ccbBuild.h"

#include <iostream>
#include <filesystem>


int ccbRun(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    // 构建
    if(arg_.hasOption("d")||arg_.hasOption("debug") 
    || arg_.hasOption("r")||arg_.hasOption("release")){
        int buildReturn = ccbBuild(arg_);
        if(buildReturn != 0){
            return buildReturn;
        }
        int runReturn;
        if(arg_.hasForward() == false){
            runReturn = runExe(absolutePath(config["project"]["target"]) , {});
        }
        else{
            runReturn = runExe(absolutePath(config["project"]["target"]) , arg_.forward().argv());
        }
        if(runReturn != 0){
            std::cout << "ccb：运行失败\n";
            return runReturn;
        }
        return 0;
    }


    std::cout << "用法：\n";
    std::cout << "  ccb run --release/-r/--debug/-d\n";
    std::cout << "  在build目录中进行构建，并在设定目录中生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";
    std::cout << "  接收-- 转发参数\n";
    return -1;
    
}
